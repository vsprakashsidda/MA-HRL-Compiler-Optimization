"""
sequence_encoder.py — Sequence Modeling for Compiler Pass History.

Implements Mamba-style Selective State Space (SSM) sequence encoder alongside
the legacy GRU encoder as described in:
  - Project_Review_Presentation.html (Section 2: Mamba Sequence Modeling)
  - Merged_Final_Submission.html

Advantages of Mamba/SSM over GRU:
  1. Linear-time O(L) execution over long pass trajectories.
  2. Selective gating mechanism dynamically forgets irrelevant early passes
     (e.g., redundant cleanup passes) while remembering critical structural changes.
  3. No vanishing gradient over deep compilation episodes.
"""

from __future__ import annotations

import logging
import math
from typing import Optional

import torch
import torch.nn as nn
import torch.nn.functional as F

logger = logging.getLogger(__name__)


class SelectiveSSMBlock(nn.Module):
    """
    Selective State Space Model (SSM) Cell.

    Formulation:
      Delta = softplus(Linear_delta(x_t))
      A_bar = exp(Delta * A_log)
      B_bar = Delta * Linear_B(x_t)
      C_bar = Linear_C(x_t)
      h_t   = A_bar * h_{t-1} + B_bar * x_t
      y_t   = C_bar * h_t
    """

    def __init__(self, embed_dim: int, state_dim: int = 32) -> None:
        super().__init__()
        self.embed_dim = embed_dim
        self.state_dim = state_dim

        # Log of diagonal state transition matrix A (initialized negatively for stability)
        self.A_log = nn.Parameter(-torch.exp(torch.rand(embed_dim, state_dim) * 2.0))

        # Input-dependent selectivity projections
        self.x_proj = nn.Linear(embed_dim, state_dim * 2 + embed_dim)
        self.out_proj = nn.Linear(embed_dim, embed_dim)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        """
        Args:
            x: [batch, seq_len, embed_dim]
        Returns:
            y: [batch, seq_len, embed_dim]
        """
        batch_size, seq_len, _ = x.shape
        proj = self.x_proj(x)  # [batch, seq_len, 2*state_dim + embed_dim]

        delta, B, C = torch.split(
            proj,
            [self.embed_dim, self.state_dim, self.state_dim],
            dim=-1,
        )
        delta = F.softplus(delta)  # [batch, seq_len, embed_dim]

        # Scan loop over sequence length
        h = torch.zeros(batch_size, self.embed_dim, self.state_dim, device=x.device)
        outputs = []

        A = torch.exp(self.A_log)  # [embed_dim, state_dim]

        for t in range(seq_len):
            dt = delta[:, t, :].unsqueeze(-1)  # [batch, embed_dim, 1]
            A_bar = torch.exp(-dt * A.unsqueeze(0))  # [batch, embed_dim, state_dim]
            B_t = B[:, t, :].unsqueeze(1)  # [batch, 1, state_dim]
            x_t = x[:, t, :].unsqueeze(-1)  # [batch, embed_dim, 1]
            B_bar = dt * B_t  # [batch, embed_dim, state_dim]

            h = A_bar * h + B_bar * x_t  # [batch, embed_dim, state_dim]

            C_t = C[:, t, :].unsqueeze(-1)  # [batch, state_dim, 1]
            y_t = torch.matmul(h, C_t).squeeze(-1)  # [batch, embed_dim]
            outputs.append(y_t)

        y = torch.stack(outputs, dim=1)  # [batch, seq_len, embed_dim]
        return self.out_proj(y)


class MambaHistoryEncoder(nn.Module):
    """
    Mamba (State Space Model) sequence encoder for LLVM pass ordering.

    Encodes arbitrary-length pass histories into a compact 32-dimensional context vector.
    """

    def __init__(
        self,
        num_actions: int,
        embed_dim: int = 16,
        hidden_dim: int = 32,
    ) -> None:
        super().__init__()
        self.action_embed = nn.Embedding(num_actions + 1, embed_dim, padding_idx=0)
        self.ssm_block = SelectiveSSMBlock(embed_dim=embed_dim, state_dim=hidden_dim)
        self.head = nn.Linear(embed_dim, hidden_dim)
        self.hidden_dim = hidden_dim
        logger.info(
            "MambaHistoryEncoder initialized | actions=%d | embed_dim=%d | hidden_dim=%d",
            num_actions, embed_dim, hidden_dim,
        )

    def forward(self, action_history: torch.Tensor) -> torch.Tensor:
        """
        Args:
            action_history: [batch, seq_len] LongTensor of pass IDs
        Returns:
            context: [batch, hidden_dim] representing overall sequence history
        """
        if action_history.dim() == 1:
            action_history = action_history.unsqueeze(0)

        # Action embedding
        embedded = self.action_embed(action_history)  # [batch, seq_len, embed_dim]

        # Selective State Space transformation
        ssm_out = self.ssm_block(embedded)  # [batch, seq_len, embed_dim]

        # Pool last valid step or mean pool across trajectory
        last_step_context = ssm_out[:, -1, :]  # [batch, embed_dim]
        return self.head(last_step_context)  # [batch, hidden_dim]


class GRUPassHistoryEncoder(nn.Module):
    """Standard GRU-based pass history encoder."""

    def __init__(self, num_actions: int, embed_dim: int = 16, hidden_dim: int = 32) -> None:
        super().__init__()
        self.action_embed = nn.Embedding(num_actions + 1, embed_dim, padding_idx=0)
        self.gru = nn.GRU(
            input_size=embed_dim,
            hidden_size=hidden_dim,
            num_layers=1,
            batch_first=True,
        )
        self.hidden_dim = hidden_dim

    def forward(self, action_history: torch.Tensor) -> torch.Tensor:
        if action_history.dim() == 1:
            action_history = action_history.unsqueeze(0)
        embedded = self.action_embed(action_history)
        _, hidden = self.gru(embedded)
        return hidden.squeeze(0)


def create_history_encoder(
    num_actions: int,
    encoder_type: str = "mamba",
    embed_dim: int = 16,
    hidden_dim: int = 32,
) -> nn.Module:
    """Factory function to build Mamba or GRU history encoder."""
    if encoder_type.lower() in {"mamba", "ssm"}:
        return MambaHistoryEncoder(num_actions, embed_dim=embed_dim, hidden_dim=hidden_dim)
    return GRUPassHistoryEncoder(num_actions, embed_dim=embed_dim, hidden_dim=hidden_dim)
