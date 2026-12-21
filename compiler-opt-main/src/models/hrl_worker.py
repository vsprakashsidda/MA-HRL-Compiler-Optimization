"""
HRL Worker — Tactical refinement module.

IMPROVEMENT 1 — ACTION MASKING:
    Added action_mask parameter to forward(). Any action index flagged False
    in the mask has its logit set to -1e9 before Softmax, giving it exactly 0%
    probability. This prevents the compiler environment from crashing when the
    agent would otherwise select an illegal pass combination.
"""

import torch
import torch.nn as nn
import torch.nn.functional as F
from typing import Optional
from ..actions.micro_actions import NUM_MICRO_ACTIONS


class HRLWorker(nn.Module):
    """
    Tactical Worker Module.

    Input : state_emb + macro_onehot + history_emb
    Output: Softmax distribution over NUM_MICRO_ACTIONS

    Supports optional action_mask to zero-out illegal actions before Softmax.
    """

    def __init__(self, state_dim: int, num_macros: int, history_dim: int = 32, hidden_dim: int = 256) -> None:
        super(HRLWorker, self).__init__()

        # Input: state (128) + macro (25) + history (32) = 185
        input_dim = state_dim + num_macros + history_dim

        self.net = nn.Sequential(
            nn.Linear(input_dim, hidden_dim),
            nn.SiLU(),
            nn.Linear(hidden_dim, hidden_dim),
            nn.SiLU(),
            nn.Linear(hidden_dim, NUM_MICRO_ACTIONS),
        )

    def forward(
        self,
        state_emb: torch.Tensor,
        macro_onehot: torch.Tensor,
        history_emb: torch.Tensor,
        action_mask: Optional[torch.Tensor] = None,
    ) -> torch.Tensor:
        """
        Args:
            state_emb   : [batch, state_dim]
            macro_onehot: [batch, num_macros]
            history_emb : [batch, history_dim]
            action_mask : [batch, NUM_MICRO_ACTIONS] bool tensor, or None.
                          True  = action is valid.
                          False = action is illegal → logit set to -1e9.

        Returns:
            probs : [batch, NUM_MICRO_ACTIONS]  (sums to 1, illegal actions = 0)
        """
        worker_input = torch.cat([state_emb, macro_onehot, history_emb], dim=-1)
        logits = self.net(worker_input)

        # IMPROVEMENT 1 — ACTION MASKING
        # Set illegal action logits to a large negative value so Softmax → 0%.
        if action_mask is not None:
            # action_mask shape: [batch, NUM_MICRO_ACTIONS] or [NUM_MICRO_ACTIONS]
            if action_mask.dim() == 1:
                action_mask = action_mask.unsqueeze(0).expand_as(logits)
            logits = logits.masked_fill(~action_mask.bool(), -1e9)

        return F.softmax(logits, dim=-1)
