"""
icm.py — Intrinsic Curiosity Module (ICM) for Compiler Phase Ordering.

Implements the curiosity-driven exploration engine described in:
  - Merged_Final_Submission.html
  - Project_Review_Presentation.html
  - Project Abstract - Multi-Agent Hierarchical RL for Compiler Optimization.pdf

Mathematical Formulation (Pathak et al. / Scaled for Compiler Graphs):
  1. Feature Encoding:
       phi_t     = phi_net(s_t)
       phi_{t+1} = phi_net(s_{t+1})

  2. Inverse Model:
       hat_a_t = g(phi_t, phi_{t+1})
       L_inv   = CrossEntropy(hat_a_t, a_t)
       Forces feature representation phi to capture only state factors
       controllable by compiler actions (ignoring superficial IR noise).

  3. Forward Model:
       hat_phi_{t+1} = f(phi_t, a_t)
       L_fwd         = 0.5 * ||hat_phi_{t+1} - phi_{t+1}||_2^2

  4. Intrinsic Reward (Curiosity Bonus):
       r_i = 0.5 * eta * ||hat_phi_{t+1} - phi_{t+1}||_2^2
       Rewinds/rewards novel, unpredicted compiler state transitions,
       overcoming the classic sparse-reward failure mode in LLVM pass search.
"""

from __future__ import annotations

import logging
from typing import Optional, Tuple

import torch
import torch.nn as nn
import torch.nn.functional as F

logger = logging.getLogger(__name__)


class IntrinsicCuriosityModule(nn.Module):
    """
    Intrinsic Curiosity Module for Compiler Optimization.

    Inputs:
      - state: [batch, state_dim] (e.g. 128-dim GNN graph state)
      - next_state: [batch, state_dim]
      - action: [batch] (Long action indices, e.g. macro action or combined pass)

    Outputs:
      - intrinsic_reward: [batch] curiosity bonus to add to extrinsic reward
      - inv_loss: inverse dynamics loss
      - fwd_loss: forward dynamics loss
    """

    def __init__(
        self,
        state_dim: int = 128,
        action_dim: int = 26,
        feature_dim: int = 64,
        hidden_dim: int = 128,
        eta: float = 0.10,
        beta_fwd: float = 0.20,
    ) -> None:
        super().__init__()
        self.state_dim = state_dim
        self.action_dim = action_dim
        self.feature_dim = feature_dim
        self.eta = eta
        self.beta_fwd = beta_fwd

        # 1. State Feature Encoder phi(s)
        self.phi_net = nn.Sequential(
            nn.Linear(state_dim, hidden_dim),
            nn.SiLU(),
            nn.Linear(hidden_dim, feature_dim),
        )

        # 2. Inverse Dynamics Model: g(phi_t, phi_{t+1}) -> action logits
        self.inverse_net = nn.Sequential(
            nn.Linear(feature_dim * 2, hidden_dim),
            nn.SiLU(),
            nn.Linear(hidden_dim, action_dim),
        )

        # 3. Forward Dynamics Model: f(phi_t, a_t) -> predicted phi_{t+1}
        self.forward_net = nn.Sequential(
            nn.Linear(feature_dim + action_dim, hidden_dim),
            nn.SiLU(),
            nn.Linear(hidden_dim, feature_dim),
        )

        logger.info(
            "IntrinsicCuriosityModule initialized | state_dim=%d | action_dim=%d | feature_dim=%d | eta=%.2f",
            state_dim, action_dim, feature_dim, eta,
        )

    def encode_state(self, state: torch.Tensor) -> torch.Tensor:
        """Projects raw 128-dim GNN state into controllable feature space."""
        return self.phi_net(state)

    def forward(
        self,
        state: torch.Tensor,
        next_state: torch.Tensor,
        action: torch.Tensor,
    ) -> Tuple[torch.Tensor, torch.Tensor, torch.Tensor]:
        """
        Computes forward prediction, inverse prediction, and intrinsic curiosity bonus.

        Args:
            state: [batch, state_dim]
            next_state: [batch, state_dim]
            action: [batch] LongTensor of action indices

        Returns:
            intrinsic_reward: [batch] (positive curiosity bonus)
            inv_loss: scalar tensor CrossEntropy loss
            fwd_loss: scalar tensor MSE loss
        """
        # Ensure correct batch dimensions
        if state.dim() == 1:
            state = state.unsqueeze(0)
        if next_state.dim() == 1:
            next_state = next_state.unsqueeze(0)
        if action.dim() == 0:
            action = action.unsqueeze(0)

        batch_size = state.size(0)

        # Feature representations
        phi = self.phi_net(state)
        phi_next = self.phi_net(next_state)

        # Inverse Dynamics: predict action from (phi, phi_next)
        inv_input = torch.cat([phi, phi_next], dim=-1)
        pred_action_logits = self.inverse_net(inv_input)
        inv_loss = F.cross_entropy(pred_action_logits, action.long())

        # One-hot encode action for forward model
        action_onehot = torch.zeros(batch_size, self.action_dim, device=state.device)
        action_onehot.scatter_(1, action.view(-1, 1).long(), 1.0)

        # Forward Dynamics: predict phi_next from (phi, action)
        fwd_input = torch.cat([phi, action_onehot], dim=-1)
        pred_phi_next = self.forward_net(fwd_input)

        # Forward MSE loss per sample: 0.5 * ||pred - actual||^2
        fwd_loss_per_sample = 0.5 * torch.sum((pred_phi_next - phi_next) ** 2, dim=-1)
        fwd_loss = fwd_loss_per_sample.mean()

        # Curiosity reward is scaled prediction error (clamped to prevent instability)
        intrinsic_reward = (self.eta * fwd_loss_per_sample).clamp(0.0, 1.0)

        return intrinsic_reward, inv_loss, fwd_loss

    def compute_curiosity_bonus(
        self,
        state: torch.Tensor,
        next_state: torch.Tensor,
        action: torch.Tensor,
    ) -> float:
        """Calculates a detached scalar curiosity bonus for inference/rollouts."""
        self.eval()
        with torch.no_grad():
            r_i, _, _ = self.forward(state, next_state, action)
            bonus = float(r_i.mean().item())
        self.train()
        return bonus
