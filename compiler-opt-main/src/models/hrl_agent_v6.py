"""
hrl_agent_v6.py — v6 HRL Agent with Action Masking, Mamba/GRU History & Foveated GNN.

Implements the multi-agent hierarchical architecture with:
  - Strategic Layer (NegotiationModule with 4 specialists: Perf, Speed, Size, Security)
  - Tactical Layer (HRLWorker with strict Action Masking)
  - Pass History Encoder (Mamba SSM or GRU)
  - Centralized Value Critic for MAPPO
"""

from __future__ import annotations

import logging
from typing import Optional, Tuple

import torch
import torch.nn as nn
import torch.nn.functional as F

from .negotiation import NegotiationModule
from .hrl_worker import HRLWorker
from .sequence_encoder import create_history_encoder
from ..actions.micro_actions import NUM_MICRO_ACTIONS
from ..config import NUM_ATOMIC_ACTIONS, NUM_ACTIONS

logger = logging.getLogger(__name__)


class HierarchicalMultiAgentV6(nn.Module):
    """
    v6 HRL Agent:
      - Shared Foveated GNN encoder (HBC V6)
      - Mamba / GRU pass history context
      - Strategic negotiation module (4 specialists + mediator)
      - Tactical worker with action masking (-1e9 logits for illegal actions)
      - Centralized critic for MAPPO
    """

    def __init__(
        self,
        state_dim: int,
        num_macros: int,
        world_model: nn.Module,
        num_actions: int = NUM_ACTIONS,
        history_encoder_type: str = "mamba",
    ) -> None:
        super().__init__()
        self.state_dim = state_dim
        self.num_macros = num_macros
        self.num_actions = num_actions
        self.history_dim = 32

        # 1. Shared GNN Encoder (from world model)
        self.world_model = world_model
        if hasattr(world_model, "base_model"):
            self.encoder = world_model.base_model.gnn_encoder
        elif hasattr(world_model, "gnn_encoder"):
            self.encoder = world_model.gnn_encoder
        else:
            self.encoder = getattr(world_model, "encoder", None)

        # 2. Sequence Memory (Mamba SSM / GRU)
        self.history_encoder = create_history_encoder(
            num_actions=num_actions,
            encoder_type=history_encoder_type,
            embed_dim=16,
            hidden_dim=self.history_dim,
        )

        # 3. Strategic Layer (Negotiation / 4 Specialists + Mediator)
        self.manager = NegotiationModule(
            state_dim=state_dim,
            num_macros=num_macros,
            world_model=world_model,
            history_dim=self.history_dim,
            action_offset=NUM_ATOMIC_ACTIONS,
        )

        # 4. Tactical Layer (HRLWorker with Action Masking)
        self.worker = HRLWorker(
            state_dim=state_dim,
            num_macros=num_macros,
            history_dim=self.history_dim,
            hidden_dim=256,
        )

        # 5. Centralized Critic for MAPPO with PopArt Target Normalization (Step 3)
        from .popart import PopArtLinear
        self.critic = nn.Sequential(
            nn.Linear(state_dim + self.history_dim, 256),
            nn.SiLU(),
            nn.Linear(256, 256),
            nn.SiLU(),
            PopArtLinear(256, 1),
        )

        logger.info(
            "HierarchicalMultiAgentV6 initialized | state_dim=%d | macros=%d | history=%s | worker=HRLWorker | PopArt=Active",
            state_dim, num_macros, history_encoder_type,
        )

    def _get_history_emb(self, graph_data: Optional[object]) -> torch.Tensor:
        device = next(self.parameters()).device
        if graph_data is None:
            return torch.zeros(1, self.history_dim, device=device)

        if hasattr(graph_data, "action_history") and graph_data.action_history is not None:
            history = graph_data.action_history
            if history.dim() == 1:
                history = history.unsqueeze(0)
            return self.history_encoder(history.to(device))
        elif hasattr(graph_data, "pass_history") and graph_data.pass_history is not None:
            hist = graph_data.pass_history
            if hist.dim() == 1:
                hist = hist.unsqueeze(0)
            action_ids = (hist * self.num_actions).long().clamp(0, self.num_actions)
            return self.history_encoder(action_ids.to(device))
        return torch.zeros(1, self.history_dim, device=device)

    def encode_state(
        self,
        x: torch.Tensor,
        edge_index: torch.Tensor,
        edge_attr: Optional[torch.Tensor] = None,
        batch: Optional[torch.Tensor] = None,
        block_map: Optional[torch.Tensor] = None,
    ) -> torch.Tensor:
        return self.encoder(x, edge_index, edge_attr=edge_attr, batch=batch, block_map=block_map)

    def get_value(
        self,
        x: torch.Tensor,
        edge_index: torch.Tensor,
        batch: Optional[torch.Tensor] = None,
        edge_attr: Optional[torch.Tensor] = None,
        graph_data: Optional[object] = None,
        normalized: bool = False,
    ) -> torch.Tensor:
        block_map = getattr(graph_data, "block_map", None) if graph_data else None
        state_emb = self.encode_state(x, edge_index, edge_attr=edge_attr, batch=batch, block_map=block_map)
        history_emb = self._get_history_emb(graph_data)
        if history_emb.size(0) != state_emb.size(0):
            history_emb = history_emb.expand(state_emb.size(0), -1)
        critic_input = torch.cat([state_emb, history_emb], dim=-1)

        from .popart import PopArtLinear
        if isinstance(self.critic[-1], PopArtLinear):
            hidden = self.critic[:-1](critic_input)
            return self.critic[-1](hidden, normalized=normalized)
        return self.critic(critic_input)

    def update_critic_stats(self, targets: torch.Tensor) -> Tuple[float, float]:
        """Updates PopArt running target statistics and preserves output weights."""
        from .popart import PopArtLinear
        if isinstance(self.critic[-1], PopArtLinear):
            return self.critic[-1].update_parameters(targets)
        return 0.0, 1.0

    def normalize_critic_targets(self, targets: torch.Tensor) -> torch.Tensor:
        """Normalizes return targets into standardized scale for stable critic loss."""
        from .popart import PopArtLinear
        if isinstance(self.critic[-1], PopArtLinear):
            return self.critic[-1].normalize_targets(targets)
        return targets

    def get_macro_action(
        self,
        x: torch.Tensor,
        edge_index: torch.Tensor,
        batch: Optional[torch.Tensor] = None,
        edge_attr: Optional[torch.Tensor] = None,
        graph_data: Optional[object] = None,
    ) -> Tuple[torch.Tensor, torch.Tensor]:
        block_map = getattr(graph_data, "block_map", None) if graph_data else None
        state_emb = self.encode_state(x, edge_index, edge_attr=edge_attr, batch=batch, block_map=block_map)
        history_emb = self._get_history_emb(graph_data)
        if history_emb.size(0) != state_emb.size(0):
            history_emb = history_emb.expand(state_emb.size(0), -1)

        macro_probs, agent_weights = self.manager(
            x, edge_index, batch, state_emb,
            edge_attr=edge_attr,
            history_emb=history_emb,
            graph_data=graph_data,
        )
        return macro_probs, agent_weights

    def get_micro_action(
        self,
        x: torch.Tensor,
        edge_index: torch.Tensor,
        batch: Optional[torch.Tensor] = None,
        macro_idx: Optional[torch.Tensor] = None,
        edge_attr: Optional[torch.Tensor] = None,
        graph_data: Optional[object] = None,
        action_mask: Optional[torch.Tensor] = None,
    ) -> torch.Tensor:
        """
        Calculates tactical micro-action probabilities with ACTION MASKING.
        Invalid actions get -1e9 logit -> 0% softmax probability.
        """
        block_map = getattr(graph_data, "block_map", None) if graph_data else None
        state_emb = self.encode_state(x, edge_index, edge_attr=edge_attr, batch=batch, block_map=block_map)
        history_emb = self._get_history_emb(graph_data)
        if history_emb.size(0) != state_emb.size(0):
            history_emb = history_emb.expand(state_emb.size(0), -1)

        batch_size = state_emb.size(0)
        macro_onehot = torch.zeros(batch_size, self.num_macros, device=state_emb.device)
        if macro_idx is not None:
            macro_onehot.scatter_(1, macro_idx.view(-1, 1).long(), 1.0)

        # Uses HRLWorker which implements Improvement 1: Action Masking
        probs = self.worker(state_emb, macro_onehot, history_emb, action_mask=action_mask)
        # Return raw logits or log-probs for distribution sampling
        logits = torch.log(probs.clamp(min=1e-9))
        return logits


def create_hrl_agent_v6(
    state_dim: int,
    num_macros: int,
    world_model_path: Optional[str] = None,
    gnn_layers: int = 6,
    num_actions: int = NUM_ACTIONS,
    history_encoder_type: str = "mamba",
) -> HierarchicalMultiAgentV6:
    """Factory creating the enhanced v6 HRL Agent."""
    from .world_model_v7 import WorldModelV7
    from .world_model import WorldModel

    try:
        wm = WorldModel(state_dim=state_dim, action_dim=num_actions, gnn_layers=gnn_layers)
    except Exception:
        wm = WorldModelV7(state_dim=state_dim, action_dim=num_actions, gnn_layers=gnn_layers)

    if world_model_path and torch.cuda.is_available():
        ckpt = torch.load(world_model_path, map_location="cpu", weights_only=False)
        wm.load_state_dict(ckpt.get("model_state_dict", ckpt), strict=False)
        logger.info("Loaded world model weights from %s", world_model_path)

    return HierarchicalMultiAgentV6(
        state_dim=state_dim,
        num_macros=num_macros,
        world_model=wm,
        num_actions=num_actions,
        history_encoder_type=history_encoder_type,
    )
