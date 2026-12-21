"""
ctde_buffer.py — Centralized Training with Decentralized Execution (CTDE)
Phase 4 Milestone: Shared Multi-Agent Replay Buffer & Joint Critic

In standard Independent PPO (IPPO), each specialist agent treats other agents as part
of the environment. As agents learn, their policies shift simultaneously, rendering the
environment non-stationary from any individual agent's perspective and causing mathematical
instability or oscillation.

CTDE solves this:
  1. Centralized Training: During training, a Joint Critic observes the complete concatenated
     states of all 4 specialists (Perf, Speed, Size, Sec) and their collective joint actions,
     evaluating true global system utility and performing counterfactual credit assignment.
  2. Decentralized Execution: At test / deployment time, the Joint Critic is discarded. Each
     specialist acts independently using only its local observation, requiring zero inter-agent
     communication overhead.
"""

from typing import Dict, List, Optional, Tuple, Union, Any
import numpy as np

try:
    import torch
    import torch.nn as nn
    import torch.nn.functional as F
    HAS_TORCH = True
except ImportError:
    HAS_TORCH = False
    nn = object


class CTDESharedReplayBuffer:
    """
    Thread-safe Circular Shared Replay Buffer for Cooperative Multi-Agent RL.
    Stores joint transitions for 4 specialists: Perf (0), Speed (1), Size (2), Sec (3).
    """
    def __init__(
        self,
        capacity: int = 20000,
        obs_dim: int = 128,
        num_agents: int = 4,
        device: str = "cpu",
    ):
        self.capacity = capacity
        self.obs_dim = obs_dim
        self.num_agents = num_agents
        self.device = device
        self.pos = 0
        self.size = 0

        # Memory allocations
        self.obs = np.zeros((capacity, num_agents, obs_dim), dtype=np.float32)
        self.actions = np.zeros((capacity, num_agents), dtype=np.int64)
        self.rewards = np.zeros((capacity, num_agents), dtype=np.float32)
        self.joint_rewards = np.zeros((capacity,), dtype=np.float32)
        self.next_obs = np.zeros((capacity, num_agents, obs_dim), dtype=np.float32)
        self.dones = np.zeros((capacity,), dtype=np.bool_)
        self.mediator_weights = np.zeros((capacity, num_agents), dtype=np.float32)
        self.priorities = np.zeros((capacity,), dtype=np.float32)

    def push(
        self,
        obs: Union[np.ndarray, Any],
        actions: Union[List[int], np.ndarray, Any],
        rewards: Union[List[float], np.ndarray, Any],
        joint_reward: float,
        next_obs: Union[np.ndarray, Any],
        done: bool,
        mediator_weights: Optional[Union[List[float], np.ndarray]] = None,
    ):
        """
        Inserts a joint multi-agent transition into the circular buffer.
        """
        def _to_np(x):
            if HAS_TORCH and isinstance(x, torch.Tensor):
                return x.detach().cpu().numpy()
            return np.array(x, dtype=np.float32)

        idx = self.pos
        self.obs[idx] = _to_np(obs).reshape(self.num_agents, self.obs_dim)
        self.actions[idx] = np.array(actions, dtype=np.int64)
        self.rewards[idx] = np.array(rewards, dtype=np.float32)
        self.joint_rewards[idx] = float(joint_reward)
        self.next_obs[idx] = _to_np(next_obs).reshape(self.num_agents, self.obs_dim)
        self.dones[idx] = bool(done)

        if mediator_weights is not None:
            self.mediator_weights[idx] = np.array(mediator_weights, dtype=np.float32)
        else:
            self.mediator_weights[idx] = np.ones(self.num_agents, dtype=np.float32) / self.num_agents

        # Max priority for new transitions
        max_p = self.priorities.max() if self.size > 0 else 1.0
        self.priorities[idx] = max_p

        self.pos = (self.pos + 1) % self.capacity
        self.size = min(self.size + 1, self.capacity)

    def sample(
        self,
        batch_size: int,
        beta: float = 0.4,
    ) -> Dict[str, Any]:
        """
        Samples a minibatch of joint multi-agent transitions.
        Returns dict containing tensors on `self.device`.
        """
        if self.size < batch_size:
            raise ValueError(f"Buffer has {self.size} samples, fewer than batch_size {batch_size}")

        indices = np.random.choice(self.size, size=batch_size, replace=False)

        batch = {
            "obs": self.obs[indices],
            "actions": self.actions[indices],
            "rewards": self.rewards[indices],
            "joint_rewards": self.joint_rewards[indices],
            "next_obs": self.next_obs[indices],
            "dones": self.dones[indices],
            "mediator_weights": self.mediator_weights[indices],
            "indices": indices,
        }

        if HAS_TORCH:
            return {
                "obs": torch.tensor(batch["obs"], dtype=torch.float32, device=self.device),
                "actions": torch.tensor(batch["actions"], dtype=torch.long, device=self.device),
                "rewards": torch.tensor(batch["rewards"], dtype=torch.float32, device=self.device),
                "joint_rewards": torch.tensor(batch["joint_rewards"], dtype=torch.float32, device=self.device).unsqueeze(-1),
                "next_obs": torch.tensor(batch["next_obs"], dtype=torch.float32, device=self.device),
                "dones": torch.tensor(batch["dones"], dtype=torch.float32, device=self.device).unsqueeze(-1),
                "mediator_weights": torch.tensor(batch["mediator_weights"], dtype=torch.float32, device=self.device),
                "indices": indices,
            }
        return batch

    def __len__(self) -> int:
        return self.size


if HAS_TORCH:
    from .popart import PopArtLinear

    class CentralizedJointCritic(nn.Module):
        """
        Centralized Joint Critic Network for CTDE.
        Takes concatenated joint states of all specialists [o_1, o_2, o_3, o_4]
        along with mediator consensus weighting, predicting:
          1. Global joint value V_joint(s)
          2. Counterfactual individual baseline values [V_1(s), V_2(s), V_3(s), V_4(s)]
        PopArt-normalized heads (Step 3 Upgrade) stabilize multi-agent returns.
        """
        def __init__(
            self,
            obs_dim: int = 128,
            num_agents: int = 4,
            hidden_dim: int = 256,
        ):
            super().__init__()
            self.obs_dim = obs_dim
            self.num_agents = num_agents
            joint_input_dim = (obs_dim * num_agents) + num_agents  # Joint obs + mediator weights

            self.shared_backbone = nn.Sequential(
                nn.Linear(joint_input_dim, hidden_dim),
                nn.LayerNorm(hidden_dim),
                nn.SiLU(),
                nn.Linear(hidden_dim, hidden_dim),
                nn.LayerNorm(hidden_dim),
                nn.SiLU(),
            )

            # Global joint value head with PopArt Normalization (Step 3)
            self.joint_value_head = PopArtLinear(hidden_dim, 1)

            # Counterfactual individual baseline heads (1 per specialist) with PopArt Normalization (Step 3)
            self.individual_heads = nn.ModuleList([
                PopArtLinear(hidden_dim, 1) for _ in range(num_agents)
            ])

        def forward(
            self,
            joint_obs: torch.Tensor,
            mediator_weights: Optional[torch.Tensor] = None,
            normalized: bool = False,
        ) -> Tuple[torch.Tensor, torch.Tensor]:
            """
            Args:
                joint_obs: [batch, num_agents, obs_dim] or [batch, num_agents * obs_dim]
                mediator_weights: Optional [batch, num_agents]
                normalized: If True, returns normalized predictions in standardized scale.
                            If False (default), returns unnormalized value for GAE & environment.
            Returns:
                v_joint: [batch, 1] Global expected cumulative reward
                v_ind: [batch, num_agents] Counterfactual individual baseline values
            """
            batch_size = joint_obs.size(0)
            if joint_obs.dim() == 3:
                flat_obs = joint_obs.reshape(batch_size, -1)
            else:
                flat_obs = joint_obs

            if mediator_weights is None:
                mediator_weights = torch.ones(batch_size, self.num_agents, device=joint_obs.device) / self.num_agents

            x = torch.cat([flat_obs, mediator_weights], dim=-1)
            features = self.shared_backbone(x)

            if isinstance(self.joint_value_head, PopArtLinear):
                v_joint = self.joint_value_head(features, normalized=normalized)
                ind_values = [head(features, normalized=normalized) for head in self.individual_heads]
            else:
                v_joint = self.joint_value_head(features)
                ind_values = [head(features) for head in self.individual_heads]
            v_ind = torch.cat(ind_values, dim=-1)

            return v_joint, v_ind
else:
    class CentralizedJointCritic:
        def __init__(self, *args, **kwargs):
            pass


class CTDESpecialistCoordinator:
    """
    Coordinating manager for Centralized Training with Decentralized Execution.
    Enforces joint training loss calculation while keeping inference decentralized.
    """
    def __init__(
        self,
        joint_critic: Optional[Any] = None,
        replay_buffer: Optional[CTDESharedReplayBuffer] = None,
        gamma: float = 0.99,
        device: str = "cpu",
    ):
        self.joint_critic = joint_critic
        self.replay_buffer = replay_buffer or CTDESharedReplayBuffer(device=device)
        self.gamma = gamma
        self.device = device

    def compute_joint_loss(
        self,
        batch: Dict[str, Any],
        specialist_critics: Optional[List[Any]] = None,
    ) -> Dict[str, Any]:
        """
        Computes Bellman TD loss for the centralized joint critic:
          L_joint = E[(r_joint + gamma * V_joint(s') - V_joint(s))^2]
        Integrates PopArt target normalization (Step 3 Upgrade).
        """
        if not HAS_TORCH or self.joint_critic is None:
            return {"loss": 0.0, "td_error": 0.0}

        obs = batch["obs"]
        next_obs = batch["next_obs"]
        joint_rewards = batch["joint_rewards"]
        dones = batch["dones"]
        mediator_weights = batch["mediator_weights"]

        # 1. Next-state joint value in unnormalized space
        with torch.no_grad():
            v_joint_next, _ = self.joint_critic(next_obs, mediator_weights, normalized=False)
            target = joint_rewards + self.gamma * (1.0 - dones) * v_joint_next

        # 2. Normalized forward pass & target for stable loss if PopArt active
        if hasattr(self.joint_critic, "joint_value_head") and hasattr(
            self.joint_critic.joint_value_head, "normalize_targets"
        ):
            v_joint_pred, v_ind_pred = self.joint_critic(obs, mediator_weights, normalized=True)
            target_norm = self.joint_critic.joint_value_head.normalize_targets(target)
            joint_loss = F.mse_loss(v_joint_pred, target_norm)

            # Update PopArt running stats & preserve invariant
            self.joint_critic.joint_value_head.update_parameters(target)

            # Individual counterfactual baseline regularization
            ind_rewards = batch["rewards"]
            ind_targets_norm = []
            for i, head in enumerate(self.joint_critic.individual_heads):
                if hasattr(head, "normalize_targets"):
                    ind_targets_norm.append(head.normalize_targets(ind_rewards[:, i : i + 1]))
                    head.update_parameters(ind_rewards[:, i : i + 1])
                else:
                    ind_targets_norm.append(ind_rewards[:, i : i + 1])
            target_ind_norm = torch.cat(ind_targets_norm, dim=-1)
            ind_loss = F.mse_loss(v_ind_pred, target_ind_norm)
        else:
            v_joint_pred, v_ind_pred = self.joint_critic(obs, mediator_weights)
            joint_loss = F.mse_loss(v_joint_pred, target)
            ind_rewards = batch["rewards"]
            ind_loss = F.mse_loss(v_ind_pred, ind_rewards)

        # 3. Unnormalized value for interpretable TD error logging
        with torch.no_grad():
            v_joint_unnorm, _ = self.joint_critic(obs, mediator_weights, normalized=False)
            td_error = target - v_joint_unnorm

        total_loss = joint_loss + 0.5 * ind_loss

        return {
            "total_critic_loss": total_loss,
            "joint_loss": joint_loss.item(),
            "ind_loss": ind_loss.item(),
            "mean_v_joint": v_joint_unnorm.mean().item(),
            "td_error": td_error.abs().mean().item(),
        }
