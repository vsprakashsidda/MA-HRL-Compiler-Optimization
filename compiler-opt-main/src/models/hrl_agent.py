"""
HRL Agent — Full agent assembly.

IMPROVEMENTS APPLIED:
  2. FULL TYPE ANNOTATIONS : All method signatures carry Dict/List/Tensor/Optional types.
  3. STRUCTURED LOGGING    : print() replaced with logging.getLogger(__name__) calls
                             at INFO / WARNING / DEBUG levels.
"""

import logging
import torch
import torch.nn as nn
import torch.nn.functional as F
from typing import Optional, Tuple

from .negotiation import NegotiationModule
from .hrl_worker import HRLWorker
from ..actions.micro_actions import NUM_MICRO_ACTIONS
from ..config import NUM_ATOMIC_ACTIONS

logger = logging.getLogger(__name__)


class GRUPassHistoryEncoder(nn.Module):
    """Encode the variable-length sequence of applied passes into a fixed context vector."""

    def __init__(self, num_actions: int, embed_dim: int = 16, hidden_dim: int = 32) -> None:
        super().__init__()
        self.action_embed = nn.Embedding(num_actions + 1, embed_dim, padding_idx=0)
        self.gru = nn.GRU(
            input_size=embed_dim,
            hidden_size=hidden_dim,
            num_layers=1,
            batch_first=True,
        )

    def forward(self, action_history: torch.Tensor) -> torch.Tensor:
        """
        Args:
            action_history: [batch, seq_len] LongTensor of past action IDs.
        Returns:
            hidden: [batch, hidden_dim]
        """
        embedded = self.action_embed(action_history)
        _, hidden = self.gru(embedded)
        return hidden.squeeze(0)


class HRLAgent(nn.Module):
    """
    v8 HRL Agent:
      - v8.5 GNN encoder (shared from CalibratedWorldModel)
      - Calibrated World Model (Hurdle Gating + Industrial Scale)
      - GRU pass-history encoder (full episode memory)
      - Type annotations on all public methods
      - Structured logging (no bare print calls)
    """

    def __init__(
        self,
        state_dim: int,
        num_macros: int,
        world_model: nn.Module,
        num_actions: int = 151,
    ) -> None:
        super().__init__()
        logger.info(
            "Initialising HRLAgent | state_dim=%d | num_macros=%d | num_actions=%d",
            state_dim, num_macros, num_actions,
        )

        # 1. Calibrated World Model
        self.world_model = world_model
        self.encoder = world_model.base_model.gnn_encoder

        # 2. GRU Pass History Encoder
        self.history_encoder = GRUPassHistoryEncoder(
            num_actions=num_actions,
            embed_dim=16,
            hidden_dim=32,
        )
        self.history_dim = 32

        # 3. Strategic Layer (Negotiation / Manager)
        self.manager = NegotiationModule(
            state_dim,
            num_macros,
            world_model,
            history_dim=32,
            action_offset=NUM_ATOMIC_ACTIONS,
        )

        # 4. Tactical Layer (Worker)
        self.worker = HRLWorker(state_dim, num_macros, history_dim=32, hidden_dim=256)

        # 5. Centralized Critic for MAPPO with PopArt Target Normalization (Step 3)
        from .popart import PopArtLinear
        self.critic = nn.Sequential(
            nn.Linear(state_dim + self.history_dim, 256),
            nn.SiLU(),
            nn.Linear(256, 256),
            nn.SiLU(),
            PopArtLinear(256, 1),
        )

    def forward(
        self,
        x: torch.Tensor,
        edge_index: torch.Tensor,
        batch: Optional[torch.Tensor],
        edge_attr: Optional[torch.Tensor] = None,
        action_history: Optional[torch.Tensor] = None,
        graph_data: Optional[object] = None,
    ) -> Tuple[torch.Tensor, torch.Tensor, torch.Tensor, torch.Tensor]:
        """
        Policy forward pass.

        Steps:
          1. Encodes graph structure → state_emb
          2. Encodes temporal pass history → history_emb
          3. Negotiates a macro goal via 4 specialists (Strategic layer)

        Returns:
            macro_probs   : [batch, num_macros]
            agent_weights : [batch, 4]
            history_emb   : [batch, history_dim]
            state_emb     : [batch, state_dim]
        """
        # 1. State encoding
        block_map = getattr(graph_data, "block_map", None)
        state_emb = self.encoder(x, edge_index, edge_attr, batch=batch, block_map=block_map)
        logger.debug("State embedding shape: %s", tuple(state_emb.shape))

        # 2. History encoding
        if action_history is None:
            action_history = torch.zeros(
                state_emb.size(0), 1, dtype=torch.long, device=state_emb.device
            )
        history_emb = self.history_encoder(action_history)

        # 3. Manager negotiation
        macro_probs, agent_weights = self.manager(
            x, edge_index, batch, state_emb,
            edge_attr=edge_attr,
            history_emb=history_emb,
            graph_data=graph_data,
        )

        return macro_probs, agent_weights, history_emb, state_emb

    def get_value(self, state_emb: torch.Tensor, history_emb: torch.Tensor, normalized: bool = False) -> torch.Tensor:
        """Centralized value estimate for MAPPO with PopArt support."""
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

    def get_worker_act(
        self,
        state_emb: torch.Tensor,
        macro_onehot: torch.Tensor,
        history_emb: torch.Tensor,
        action_mask: Optional[torch.Tensor] = None,
    ) -> torch.Tensor:
        """
        Tactical worker action probabilities.

        Args:
            action_mask: optional [batch, NUM_MICRO_ACTIONS] bool mask.
                         False → logit set to -1e9 (IMPROVEMENT 1 — Action Masking).
        """
        return self.worker(state_emb, macro_onehot, history_emb, action_mask=action_mask)
