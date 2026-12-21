"""
popart.py — PopArt Normalization (Preserving Outputs Precisely, while Adaptively Rescaling Targets)
Phase 1 Upgrade (Step 3): Critic Stabilization & Target Normalization

References:
  - van Hasselt et al., "Learning values across many orders of magnitude", NeurIPS 2016.
  - Hessel et al., "Rainbow: Combining Improvements in Deep Reinforcement Learning", AAAI 2018.

Mathematical Mechanics:
  1. Tracks target mean (mu) and variance (sigma^2) online using an Exponential Moving Average (EMA).
  2. The network's value output layer learns normalized value targets:
       \\tilde{v} = W * x + b
     Unnormalized value predictions for environmental Bellman returns:
       v = sigma * \\tilde{v} + mu
  3. When mu and sigma shift, weights and biases are updated via the 'Pop' invariant transformation:
       W_new = (sigma_old / sigma_new) * W_old
       b_new = (sigma_old * b_old + mu_old - mu_new) / sigma_new
     This guarantees the network's unnormalized output remains PRECISELY unchanged across scale shifts.
  4. Keeps Critic targets strictly bounded in normalized space, preventing NaN loss explosions
     when Manager (macro) and Worker (micro) generate vastly different return scales.
"""

from __future__ import annotations

import logging
from typing import Optional, Tuple
import torch
import torch.nn as nn
import torch.nn.functional as F

logger = logging.getLogger(__name__)


class PopArtLinear(nn.Module):
    """
    PopArt-normalized Linear Output Layer.
    Drop-in replacement for nn.Linear at the head of Value Critic networks.
    """

    def __init__(
        self,
        in_features: int,
        out_features: int = 1,
        beta: float = 0.005,
        epsilon: float = 1e-4,
    ) -> None:
        super().__init__()
        self.in_features = in_features
        self.out_features = out_features
        self.beta = beta
        self.epsilon = epsilon

        self.weight = nn.Parameter(torch.empty(out_features, in_features))
        self.bias = nn.Parameter(torch.empty(out_features))

        # Running target statistics buffers
        self.register_buffer("mu", torch.zeros(out_features, dtype=torch.float32))
        self.register_buffer("nu", torch.ones(out_features, dtype=torch.float32))
        self.register_buffer("sigma", torch.ones(out_features, dtype=torch.float32))
        self.register_buffer("step_count", torch.zeros(1, dtype=torch.float32))

        self.reset_parameters()

    def reset_parameters(self) -> None:
        nn.init.orthogonal_(self.weight, gain=1.0)
        nn.init.constant_(self.bias, 0.0)

    def forward(self, x: torch.Tensor, normalized: bool = False) -> torch.Tensor:
        """
        Forward pass.
        Args:
            x: Input tensor of shape [batch, in_features]
            normalized: If True, returns normalized value prediction in standardized scale.
                        If False (default), returns unnormalized value for GAE and environment.
        """
        norm_v = F.linear(x, self.weight, self.bias)
        if normalized:
            return norm_v
        return norm_v * self.sigma + self.mu

    def normalize_targets(self, targets: torch.Tensor) -> torch.Tensor:
        """
        Normalizes return targets into standardized scale: \\tilde{y} = (y - mu) / sigma
        """
        if targets.dim() == 1:
            targets = targets.unsqueeze(-1)
        return (targets - self.mu) / torch.clamp(self.sigma, min=self.epsilon)

    def denormalize_values(self, normalized_values: torch.Tensor) -> torch.Tensor:
        """
        Denormalizes predictions: v = sigma * \\tilde{v} + mu
        """
        return normalized_values * self.sigma + self.mu

    @torch.no_grad()
    def update_parameters(self, targets: torch.Tensor) -> Tuple[float, float]:
        """
        Updates running target statistics (mu, sigma) and preserves output precisely (Pop)
        by updating weights and biases.

        Returns:
            (mu_val, sigma_val): updated running scalar statistics.
        """
        if targets.numel() == 0:
            return float(self.mu.mean().item()), float(self.sigma.mean().item())

        device = self.weight.device
        t = targets.detach().to(device).float()
        if t.dim() == 1:
            t = t.unsqueeze(-1)

        batch_mean = t.mean(dim=0)
        batch_sq_mean = (t ** 2).mean(dim=0)

        old_mu = self.mu.clone()
        old_sigma = self.sigma.clone()

        if self.step_count.item() == 0:
            self.mu.copy_(batch_mean)
            self.nu.copy_(batch_sq_mean)
            self.step_count.add_(1)
        else:
            self.mu.mul_(1.0 - self.beta).add_(batch_mean * self.beta)
            self.nu.mul_(1.0 - self.beta).add_(batch_sq_mean * self.beta)
            self.step_count.add_(1)

        # Variance = E[y^2] - (E[y])^2
        variance = torch.clamp(self.nu - self.mu ** 2, min=self.epsilon)
        new_sigma = torch.sqrt(variance)
        new_sigma = torch.clamp(new_sigma, min=1e-4, max=1e6)

        # Pop Step: preserve outputs precisely across the normalization shift
        sigma_ratio = old_sigma / new_sigma
        self.weight.data.mul_(sigma_ratio.unsqueeze(-1))
        self.bias.data.mul_(sigma_ratio).add_((old_mu - self.mu) / new_sigma)

        self.sigma.copy_(new_sigma)
        return float(self.mu.mean().item()), float(self.sigma.mean().item())

    def _load_from_state_dict(
        self, state_dict, prefix, local_metadata, strict, missing_keys, unexpected_keys, error_msgs
    ):
        """Allows loading legacy checkpoints that do not contain mu, nu, sigma buffers."""
        for key in ["mu", "nu", "sigma", "step_count"]:
            full_key = prefix + key
            if full_key not in state_dict:
                if key in ["sigma", "nu"]:
                    state_dict[full_key] = torch.ones(self.out_features, dtype=torch.float32)
                elif key == "step_count":
                    state_dict[full_key] = torch.zeros(1, dtype=torch.float32)
                else:
                    state_dict[full_key] = torch.zeros(self.out_features, dtype=torch.float32)
        super()._load_from_state_dict(
            state_dict, prefix, local_metadata, strict, missing_keys, unexpected_keys, error_msgs
        )

