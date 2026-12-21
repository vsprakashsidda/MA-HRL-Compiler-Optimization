"""
programl_hgt_encoder.py — Heterogeneous Graph Transformer (HGT) GNN Encoder (Step 5 Upgrade)

Processes ProGraML HeteroData containing:
  - Node Types: 'instruction', 'variable', 'constant'
  - Relational Edges: defines, used_by, control_flow, and bidirectional inverses.

Uses PyTorch Geometric's `HGTConv` (Hu et al., WWW 2020) to perform relational
cross-attention across heterogeneous node and edge types, giving the GNN "eyes"
to perceive register pressure, memory dependencies, and data-flow bottlenecks.
"""

from __future__ import annotations

import logging
from typing import Dict, List, Optional, Tuple, Union

import torch
import torch.nn as nn
import torch.nn.functional as F
from torch_geometric.data import HeteroData
from torch_geometric.nn import HGTConv, RGCNConv, global_max_pool, global_mean_pool

logger = logging.getLogger(__name__)

DEFAULT_METADATA = (
    ["instruction", "variable", "constant"],
    [
        ("instruction", "defines", "variable"),
        ("variable", "defined_by", "instruction"),
        ("variable", "used_by", "instruction"),
        ("instruction", "uses", "variable"),
        ("constant", "used_by", "instruction"),
        ("instruction", "uses_constant", "constant"),
        ("instruction", "control_flow", "instruction"),
        ("instruction", "control_from", "instruction"),
        ("instruction", "controls", "instruction"),
        ("instruction", "controlled_by", "instruction"),
        ("variable", "controls", "instruction"),
        ("instruction", "controlled_by_var", "variable"),
    ],
)


class ProgramlHGTEncoder(nn.Module):
    """
    Heterogeneous Graph Transformer (HGT) Encoder.
    Drop-in GNN Encoder for compiler optimization with ProGraML representations.
    """

    def __init__(
        self,
        node_dims: Optional[Dict[str, int]] = None,
        hidden_dim: int = 128,
        output_dim: int = 128,
        num_layers: int = 4,
        num_heads: int = 4,
        metadata: Optional[Tuple[List[str], List[Tuple[str, str, str]]]] = None,
    ) -> None:
        super().__init__()
        self.hidden_dim = hidden_dim
        self.output_dim = output_dim
        self.num_layers = num_layers
        self.num_heads = num_heads
        self.metadata = metadata or DEFAULT_METADATA
        self.node_types = self.metadata[0]

        # Input dimensions per node type
        self.node_dims = node_dims or {
            "instruction": 46,
            "variable": 16,
            "constant": 8,
        }

        # 1. Input Node Projections: Map heterogeneous feature dimensions to unified hidden_dim
        self.node_projs = nn.ModuleDict()
        for nt, dim in self.node_dims.items():
            self.node_projs[nt] = nn.Sequential(
                nn.Linear(dim, hidden_dim),
                nn.SiLU(),
                nn.LayerNorm(hidden_dim),
            )

        # 2. Relational HGTConv Layers with LayerNorm and Residuals
        self.convs = nn.ModuleList()
        self.norms = nn.ModuleList()
        for _ in range(num_layers):
            self.convs.append(
                HGTConv(
                    in_channels=hidden_dim,
                    out_channels=hidden_dim,
                    metadata=self.metadata,
                    heads=num_heads,
                )
            )
            # Per-node-type LayerNorm
            norm_dict = nn.ModuleDict({nt: nn.LayerNorm(hidden_dim) for nt in self.node_types})
            self.norms.append(norm_dict)

        # 3. Multi-Signal Pooling & Output Projection
        self.output_proj = nn.Sequential(
            nn.Linear(hidden_dim * 2, hidden_dim),
            nn.SiLU(),
            nn.Linear(hidden_dim, output_dim),
        )

        # 4. Fallback Homogeneous RGCN for legacy (x, edge_index) inputs
        self.legacy_input_proj = nn.Linear(self.node_dims.get("instruction", 46), hidden_dim)
        self.legacy_convs = nn.ModuleList([
            RGCNConv(hidden_dim, hidden_dim, num_relations=10) for _ in range(2)
        ])
        self.legacy_norms = nn.ModuleList([nn.LayerNorm(hidden_dim) for _ in range(2)])

    def forward(
        self,
        data_or_x: Union[HeteroData, torch.Tensor],
        edge_index: Optional[torch.Tensor] = None,
        edge_attr: Optional[torch.Tensor] = None,
        batch: Optional[torch.Tensor] = None,
        block_map: Optional[torch.Tensor] = None,
    ) -> torch.Tensor:
        """
        Forward pass.
        Args:
            data_or_x: Either a PyG HeteroData object OR homogeneous instruction node tensor x.
            edge_index: (Optional) Homogeneous edge index for legacy callers.
            edge_attr: (Optional) Homogeneous edge attributes.
            batch: (Optional) Batch assignment vector.
            block_map: (Optional) Block mapping vector.
        Returns:
            Embedding tensor of shape [batch_size, output_dim].
        """
        if isinstance(data_or_x, HeteroData):
            return self._forward_hetero(data_or_x, batch=batch)
        else:
            return self._forward_homogeneous(
                data_or_x, edge_index=edge_index, edge_attr=edge_attr, batch=batch
            )

    def _forward_hetero(
        self, hetero_data: HeteroData, batch: Optional[torch.Tensor] = None
    ) -> torch.Tensor:
        device = next(self.parameters()).device

        # 1. Project heterogeneous input node features to hidden_dim
        x_dict: Dict[str, torch.Tensor] = {}
        for nt in self.node_types:
            if nt in hetero_data.node_types and hasattr(hetero_data[nt], "x") and hetero_data[nt].x is not None:
                x_raw = hetero_data[nt].x.to(device)
                proj = self.node_projs[nt]
                # If feature dimension differs from expected, handle gracefully
                in_dim = proj[0].in_features
                if x_raw.size(-1) != in_dim:
                    if x_raw.size(-1) < in_dim:
                        x_raw = F.pad(x_raw, (0, in_dim - x_raw.size(-1)))
                    else:
                        x_raw = x_raw[:, :in_dim]
                x_dict[nt] = proj(x_raw)
            else:
                # Default 1 zero-vector node if type absent
                x_dict[nt] = torch.zeros(1, self.hidden_dim, device=device)

        # 2. Extract edge index dict
        edge_index_dict = {}
        for rel in self.metadata[1]:
            if rel in hetero_data.edge_types:
                e_t = hetero_data[rel].edge_index.to(device)
                if e_t.size(1) > 0:
                    edge_index_dict[rel] = e_t
                else:
                    edge_index_dict[rel] = torch.zeros((2, 0), dtype=torch.long, device=device)
            else:
                edge_index_dict[rel] = torch.zeros((2, 0), dtype=torch.long, device=device)

        # 3. Stacked Relational HGT Message Passing
        for conv, norm_dict in zip(self.convs, self.norms):
            identity_dict = {nt: x_dict[nt] for nt in self.node_types}
            out_dict = conv(x_dict, edge_index_dict)
            for nt in self.node_types:
                if nt in out_dict:
                    updated = norm_dict[nt](out_dict[nt] + identity_dict[nt])
                    x_dict[nt] = F.silu(updated)
                else:
                    x_dict[nt] = identity_dict[nt]

        # 4. Multi-Signal Global Pooling (Mean + Max on instruction operations)
        instr_x = x_dict["instruction"]
        if batch is None:
            if hasattr(hetero_data["instruction"], "batch") and hetero_data["instruction"].batch is not None:
                batch = hetero_data["instruction"].batch.to(device)
            else:
                batch = torch.zeros(instr_x.size(0), dtype=torch.long, device=device)

        x_mean = global_mean_pool(instr_x, batch)
        x_max = global_max_pool(instr_x, batch)
        pooled = torch.cat([x_mean, x_max], dim=-1)

        # 5. Output Projection
        return self.output_proj(pooled)

    def _forward_homogeneous(
        self,
        x: torch.Tensor,
        edge_index: Optional[torch.Tensor] = None,
        edge_attr: Optional[torch.Tensor] = None,
        batch: Optional[torch.Tensor] = None,
    ) -> torch.Tensor:
        """Safe fallback path for homogeneous inputs ensuring 100% backward compatibility."""
        device = next(self.parameters()).device
        x = x.to(device)

        # Project
        in_dim = self.legacy_input_proj.in_features
        if x.size(-1) != in_dim:
            if x.size(-1) < in_dim:
                x = F.pad(x, (0, in_dim - x.size(-1)))
            else:
                x = x[:, :in_dim]
        h = F.silu(self.legacy_input_proj(x))

        if edge_index is None:
            edge_index = torch.zeros((2, 0), dtype=torch.long, device=device)
        else:
            edge_index = edge_index.to(device)

        if edge_attr is None:
            edge_attr = torch.zeros(edge_index.size(1), dtype=torch.long, device=device)
        else:
            edge_attr = edge_attr.to(device)

        # RGCN Convolution
        for conv, norm in zip(self.legacy_convs, self.legacy_norms):
            identity = h
            if edge_index.size(1) > 0:
                h = conv(h, edge_index, edge_attr)
            h = norm(F.silu(h) + identity)

        if batch is None:
            batch = torch.zeros(h.size(0), dtype=torch.long, device=device)
        else:
            batch = batch.to(device)

        h_mean = global_mean_pool(h, batch)
        h_max = global_max_pool(h, batch)
        pooled = torch.cat([h_mean, h_max], dim=-1)
        return self.output_proj(pooled)


def create_programl_hgt_encoder(
    hidden_dim: int = 128,
    output_dim: int = 128,
    num_layers: int = 4,
    num_heads: int = 4,
) -> ProgramlHGTEncoder:
    """Factory creating the ProGraML Heterogeneous Graph Transformer Encoder."""
    return ProgramlHGTEncoder(
        hidden_dim=hidden_dim,
        output_dim=output_dim,
        num_layers=num_layers,
        num_heads=num_heads,
    )

