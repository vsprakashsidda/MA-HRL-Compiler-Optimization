"""
mcts_planner.py — Multi-Step Latent Lookahead Planning via World Model
Phase 3 Milestone: Deliberative Tree Search in 128-dim Latent Space

Standard reinforcement learning in compiler optimization is purely reactive (1-step greedy).
However, compiler passes often exhibit non-monotonic utility: a pass like inlining may temporarily
inflate code size before unlocking aggressive downstream dead-code elimination and vectorization.

MCTSPlanner enables the Strategic Manager to look ahead d=5 steps into the future by simulating
pass transitions inside the World Model's learned 128-dim latent space WITHOUT executing LLVM opt
on disk. This achieves exhaustive deliberation with ZERO compiler invocation overhead.
"""

import math
from typing import Dict, List, Optional, Tuple, Union, Any
import numpy as np

try:
    import torch
    import torch.nn.functional as F
    HAS_TORCH = True
except ImportError:
    HAS_TORCH = False


class MCTSNode:
    """
    Represents a decision node in the latent imagination tree.
    """
    def __init__(
        self,
        state_emb: Any,
        parent: Optional["MCTSNode"] = None,
        action_idx: Optional[int] = None,
        prior: float = 1.0,
        depth: int = 0,
    ):
        self.state_emb = state_emb  # 128-dim latent state tensor or numpy array
        self.parent = parent
        self.action_idx = action_idx  # Action taken from parent to reach this node
        self.prior = float(prior)
        self.depth = depth

        self.children: Dict[int, "MCTSNode"] = {}
        self.visit_count: int = 0
        self.total_value: float = 0.0
        self.mean_value: float = 0.0
        self.predicted_reward: float = 0.0
        self.is_expanded: bool = False
        self.predicted_metrics: Optional[Dict[str, float]] = None

    def ucb_score(self, total_parent_visits: int, c_puct: float = 1.414) -> float:
        """
        Upper Confidence Bound applied to Trees (PUCT formula):
          U(s, a) = Q(s, a) + c_puct * P(s, a) * sqrt(N_parent) / (1 + N_child)
        """
        exploration = c_puct * self.prior * math.sqrt(max(1, total_parent_visits)) / (1.0 + self.visit_count)
        return self.mean_value + exploration

    def best_child(self, c_puct: float = 1.414) -> Tuple[int, "MCTSNode"]:
        """Select child with maximum PUCT score."""
        best_score = -float("inf")
        best_act = -1
        best_node = None
        for act, child in self.children.items():
            score = child.ucb_score(self.visit_count, c_puct=c_puct)
            if score > best_score:
                best_score = score
                best_act = act
                best_node = child
        return best_act, best_node

    def update(self, leaf_value: float):
        """Backpropagate value update up the tree."""
        self.visit_count += 1
        self.total_value += leaf_value
        self.mean_value = self.total_value / self.visit_count


class MCTSPlanner:
    """
    Monte Carlo Tree Search (MCTS) Latent Space Deliberative Planner.
    Simulates pass sequences up to depth `max_depth` using `world_model.transition_step()`.
    """
    def __init__(
        self,
        world_model: Any,
        num_actions: int = 25,
        c_puct: float = 1.414,
        max_depth: int = 5,
        num_simulations: int = 40,
        discount: float = 0.95,
        temperature: float = 1.0,
        device: str = "cpu",
    ):
        self.world_model = world_model
        self.num_actions = num_actions
        self.c_puct = c_puct
        self.max_depth = max_depth
        self.num_simulations = num_simulations
        self.discount = discount
        self.temperature = temperature
        self.device = device

    def _ensure_tensor(self, state_emb: Any) -> Any:
        if not HAS_TORCH:
            return state_emb
        if isinstance(state_emb, np.ndarray):
            t = torch.from_numpy(state_emb).float()
        elif isinstance(state_emb, torch.Tensor):
            t = state_emb.float()
        else:
            t = torch.tensor(state_emb, dtype=torch.float32)
        if t.dim() == 1:
            t = t.unsqueeze(0)
        return t.to(self.device)

    def _make_action_onehot(self, action_idx: int) -> Any:
        if not HAS_TORCH:
            onehot = np.zeros((1, self.num_actions), dtype=np.float32)
            onehot[0, action_idx] = 1.0
            return onehot
        onehot = torch.zeros(1, self.num_actions, dtype=torch.float32, device=self.device)
        onehot[0, action_idx] = 1.0
        return onehot

    def _step_latent(
        self,
        state_emb: Any,
        action_idx: int,
        num_nodes: int = 100,
        total_nodes: Optional[int] = None,
    ) -> Tuple[Any, float, Dict[str, float]]:
        """
        Executes a single step in latent space using the World Model.
        Returns (next_state_emb, step_reward, metrics_dict).
        """
        action_onehot = self._make_action_onehot(action_idx)
        
        # Check if world_model supports transition_step
        if hasattr(self.world_model, "transition_step"):
            with (torch.no_grad() if HAS_TORCH else _dummy_context()):
                try:
                    next_state, raw_metrics = self.world_model.transition_step(
                        state_emb, action_onehot, num_nodes=num_nodes, total_nodes=total_nodes
                    )
                except TypeError:
                    next_state, raw_metrics = self.world_model.transition_step(
                        state_emb, action_onehot, num_nodes=num_nodes
                    )
            
            # Extract reward from predicted metrics
            if HAS_TORCH and isinstance(raw_metrics, torch.Tensor):
                metrics_arr = raw_metrics.detach().cpu().numpy().flatten()
            elif isinstance(raw_metrics, np.ndarray):
                metrics_arr = raw_metrics.flatten()
            else:
                metrics_arr = np.zeros(6, dtype=np.float32)

            # Metrics layout: [instruction_count_delta, cycles_delta, size_delta, ...]
            # Higher speedup / reduced instructions = positive reward
            inst_delta = float(metrics_arr[0]) if len(metrics_arr) > 0 else 0.0
            size_delta = float(metrics_arr[2]) if len(metrics_arr) > 2 else 0.0
            
            # Reward: claw back speed while penalizing code bloat
            step_reward = -inst_delta - 0.05 * max(0.0, size_delta)
            metrics_dict = {
                "inst_delta": inst_delta,
                "size_delta": size_delta,
                "reward": step_reward,
            }
            return next_state, step_reward, metrics_dict
        else:
            # Fallback for mock/heuristic world models during unit tests
            step_reward = np.random.uniform(-0.02, 0.05)
            return state_emb, step_reward, {"inst_delta": 0.0, "size_delta": 0.0, "reward": step_reward}

    def search(
        self,
        root_state_emb: Any,
        prior_policy: Optional[Union[List[float], np.ndarray, Any]] = None,
        valid_action_mask: Optional[Union[List[bool], np.ndarray, Any]] = None,
        num_nodes: int = 100,
        total_nodes: Optional[int] = None,
    ) -> Dict[str, Any]:
        """
        Executes MCTS deliberation search starting from `root_state_emb`.
        
        Args:
            root_state_emb: Initial 128-dim program embedding.
            prior_policy: Optional policy distribution [num_actions] from Actor/Specialist network.
            valid_action_mask: Optional boolean mask [num_actions] (True = allowed, False = invalid).
            num_nodes: Local node count for scale context.
            total_nodes: Global node count for scale context.
            
        Returns:
            Dict containing:
              - 'best_action': Action index with highest visit count
              - 'action_distribution': Normalised visit count policy pi(a|s)
              - 'expected_value': Root expected value Q(root)
              - 'trajectory': Best anticipated trajectory [(action, reward, metrics)]
              - 'simulations_run': Total MCTS simulation rollouts executed
        """
        root_emb = self._ensure_tensor(root_state_emb)
        root = MCTSNode(state_emb=root_emb, depth=0)

        # Initialize priors
        if prior_policy is not None:
            if HAS_TORCH and isinstance(prior_policy, torch.Tensor):
                priors = prior_policy.detach().cpu().numpy().flatten()
            else:
                priors = np.array(prior_policy, dtype=np.float32).flatten()
        else:
            priors = np.ones(self.num_actions, dtype=np.float32) / self.num_actions

        # Apply valid action masking to priors
        if valid_action_mask is not None:
            if HAS_TORCH and isinstance(valid_action_mask, torch.Tensor):
                mask = valid_action_mask.detach().cpu().numpy().flatten().astype(bool)
            else:
                mask = np.array(valid_action_mask, dtype=bool).flatten()
            priors = np.where(mask, priors, 0.0)
            prior_sum = priors.sum()
            if prior_sum > 1e-8:
                priors /= prior_sum
            else:
                priors = np.where(mask, 1.0 / max(1, mask.sum()), 0.0)

        # Run MCTS simulations
        for _ in range(self.num_simulations):
            node = root
            search_path = [node]

            # 1. Selection: traverse down tree until unexpanded or leaf
            while node.is_expanded and len(node.children) > 0 and node.depth < self.max_depth:
                _, node = node.best_child(c_puct=self.c_puct)
                search_path.append(node)

            # 2. Expansion: expand children from current leaf
            leaf_value = 0.0
            if node.depth < self.max_depth and not node.is_expanded:
                node.is_expanded = True
                for act in range(self.num_actions):
                    if valid_action_mask is not None and not mask[act]:
                        continue  # Skip illegal actions
                    next_emb, step_rew, metrics = self._step_latent(
                        node.state_emb, act, num_nodes=num_nodes, total_nodes=total_nodes
                    )
                    child = MCTSNode(
                        state_emb=next_emb,
                        parent=node,
                        action_idx=act,
                        prior=float(priors[act]),
                        depth=node.depth + 1,
                    )
                    child.predicted_reward = step_rew
                    child.predicted_metrics = metrics
                    node.children[act] = child

                # Value of leaf from predicted rewards
                if len(node.children) > 0:
                    leaf_value = max(c.predicted_reward for c in node.children.values())
            else:
                leaf_value = node.predicted_reward

            # 3. Backpropagation: walk up tree and update stats
            accumulated_value = leaf_value
            for path_node in reversed(search_path):
                path_node.update(accumulated_value)
                accumulated_value = path_node.predicted_reward + self.discount * accumulated_value

        # Calculate final action visit counts
        visit_counts = np.zeros(self.num_actions, dtype=np.float32)
        for act, child in root.children.items():
            visit_counts[act] = child.visit_count

        if visit_counts.sum() > 0:
            if self.temperature <= 0.01:
                action_dist = np.zeros_like(visit_counts)
                action_dist[np.argmax(visit_counts)] = 1.0
            else:
                counts_temp = visit_counts ** (1.0 / self.temperature)
                action_dist = counts_temp / counts_temp.sum()
            best_action = int(np.argmax(visit_counts))
        else:
            best_action = int(np.argmax(priors))
            action_dist = priors

        # Trace best anticipated trajectory
        trajectory = []
        curr = root
        while curr.children and curr.depth < self.max_depth:
            best_act = max(curr.children.keys(), key=lambda a: curr.children[a].visit_count)
            curr = curr.children[best_act]
            trajectory.append({
                "depth": curr.depth,
                "action": best_act,
                "predicted_reward": curr.predicted_reward,
                "metrics": curr.predicted_metrics,
                "visits": curr.visit_count,
                "q_value": curr.mean_value,
            })

        return {
            "best_action": best_action,
            "action_distribution": action_dist,
            "expected_value": root.mean_value,
            "trajectory": trajectory,
            "simulations_run": self.num_simulations,
        }


class _dummy_context:
    def __enter__(self):
        return None
    def __exit__(self, exc_type, exc_val, exc_tb):
        return False
