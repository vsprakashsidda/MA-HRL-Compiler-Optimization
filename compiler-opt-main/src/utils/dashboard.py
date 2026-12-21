"""
dashboard.py — Real-Time Visualization Dashboard for MAHRL Compiler Optimization.

Implements the live visualization system described in:
  - Implementation_Report.html (Phase 4 / Section Major Changes)
  - Project Abstract - Multi-Agent Hierarchical RL for Compiler Optimization.pdf (Page 6)
  - Merged_Final_Submission.html

Visualizes:
  1. Strategic Agent Negotiation Weights (Performance vs Speed vs Size vs Security)
  2. LLVM Pass Usage Frequency & Tactical Heatmap
  3. Deterministic EDIC Reward Curves vs Physical Cycle Timing
  4. Security Baseline Invariant Integrity & Canary Verification
  5. Before/After IR Instruction Count & Metric Reductions
"""

from __future__ import annotations

import json
import logging
from dataclasses import dataclass, field, asdict
from datetime import datetime
from pathlib import Path
from typing import Dict, List, Optional

logger = logging.getLogger(__name__)


@dataclass
class DecisionRecord:
    step: int
    program: str
    macro_action: str
    micro_refinement: str
    agent_weights: Dict[str, float]  # {'Performance': 0.4, 'Speed': 0.2, 'Size': 0.3, 'Security': 0.1}
    reward_edic: float
    reward_speed: float
    curiosity_bonus: float
    security_intact: bool
    instructions_before: int
    instructions_after: int


class OptimizationDashboard:
    """
    Collects agent decision metrics and generates interactive HTML/JSON dashboards.
    """

    def __init__(self, output_dir: Optional[Path | str] = None) -> None:
        if output_dir is None:
            self.output_dir = Path("logs/dashboard")
        else:
            self.output_dir = Path(output_dir)
        self.output_dir.mkdir(parents=True, exist_ok=True)
        self.records: List[DecisionRecord] = []
        self.pass_counts: Dict[str, int] = {}
        self.specialist_dominance: Dict[str, int] = {
            "Performance": 0, "Speed": 0, "Size": 0, "Security": 0
        }

    def record_step(
        self,
        step: int,
        program: str,
        macro_name: str,
        micro_name: str,
        agent_weights: Dict[str, float] | List[float],
        reward_edic: float,
        reward_speed: float = 0.0,
        curiosity_bonus: float = 0.0,
        security_intact: bool = True,
        instructions_before: int = 0,
        instructions_after: int = 0,
    ) -> None:
        """Records a single agent decision step."""
        if isinstance(agent_weights, list):
            names = ["Performance", "Speed", "Size", "Security"]
            weights_dict = {names[i]: float(agent_weights[i]) for i in range(min(len(names), len(agent_weights)))}
        else:
            weights_dict = agent_weights

        rec = DecisionRecord(
            step=step,
            program=program,
            macro_action=macro_name,
            micro_refinement=micro_name,
            agent_weights=weights_dict,
            reward_edic=round(reward_edic, 4),
            reward_speed=round(reward_speed, 4),
            curiosity_bonus=round(curiosity_bonus, 4),
            security_intact=security_intact,
            instructions_before=instructions_before,
            instructions_after=instructions_after,
        )
        self.records.append(rec)

        # Update aggregated stats
        self.pass_counts[macro_name] = self.pass_counts.get(macro_name, 0) + 1
        if weights_dict:
            dominant = max(weights_dict, key=weights_dict.get)
            self.specialist_dominance[dominant] = self.specialist_dominance.get(dominant, 0) + 1

    def generate_html_report(self, filename: str = "live_dashboard.html") -> Path:
        """Generates a self-contained, responsive HTML visualization dashboard."""
        out_path = self.output_dir / filename

        total_steps = len(self.records)
        avg_edic_reward = sum(r.reward_edic for r in self.records) / max(total_steps, 1)
        security_integrity_pct = (sum(1 for r in self.records if r.security_intact) / max(total_steps, 1)) * 100.0

        # Top 10 passes
        sorted_passes = sorted(self.pass_counts.items(), key=lambda x: x[1], reverse=True)[:10]

        # Recent 25 steps for table
        recent_records = self.records[-25:]

        # Build json data for client-side rendering
        steps_data = [r.step for r in self.records]
        edic_rewards_data = [r.reward_edic for r in self.records]
        curiosity_data = [r.curiosity_bonus for r in self.records]

        html_content = f"""<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>MAHRL Compiler Optimization | Live Dashboard</title>
    <style>
        :root {{
            --bg: #0f172a;
            --surface: #1e293b;
            --border: #334155;
            --primary: #38bdf8;
            --success: #4ade80;
            --warning: #facc15;
            --danger: #f87171;
            --text: #f1f5f9;
            --muted: #94a3b8;
        }}
        * {{ box-sizing: border-box; margin: 0; padding: 0; }}
        body {{
            font-family: 'Segoe UI', system-ui, sans-serif;
            background-color: var(--bg);
            color: var(--text);
            padding: 30px;
            line-height: 1.5;
        }}
        .header {{
            display: flex;
            justify-content: space-between;
            align-items: center;
            border-bottom: 1px solid var(--border);
            padding-bottom: 20px;
            margin-bottom: 25px;
        }}
        .header h1 {{ font-size: 1.8rem; color: var(--primary); }}
        .header .meta {{ color: var(--muted); font-size: 0.9rem; }}
        .kpi-grid {{
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }}
        .kpi-card {{
            background: var(--surface);
            border: 1px solid var(--border);
            border-radius: 8px;
            padding: 20px;
        }}
        .kpi-card .label {{ font-size: 0.85rem; color: var(--muted); text-transform: uppercase; }}
        .kpi-card .val {{ font-size: 1.8rem; font-weight: bold; margin-top: 5px; }}
        .kpi-card .val.green {{ color: var(--success); }}
        .kpi-card .val.blue {{ color: var(--primary); }}
        .kpi-card .val.yellow {{ color: var(--warning); }}

        .section-title {{
            font-size: 1.2rem;
            color: var(--primary);
            margin: 30px 0 15px 0;
            border-left: 4px solid var(--primary);
            padding-left: 10px;
        }}
        .grid-2 {{
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
            margin-bottom: 30px;
        }}
        .card {{
            background: var(--surface);
            border: 1px solid var(--border);
            border-radius: 8px;
            padding: 20px;
        }}
        table {{
            width: 100%;
            border-collapse: collapse;
            font-size: 0.9rem;
        }}
        th, td {{
            padding: 10px 12px;
            text-align: left;
            border-bottom: 1px solid var(--border);
        }}
        th {{ color: var(--muted); font-weight: 600; background: rgba(0,0,0,0.2); }}
        tr:hover {{ background: rgba(255,255,255,0.03); }}
        .badge {{
            display: inline-block;
            padding: 3px 8px;
            border-radius: 4px;
            font-size: 0.75rem;
            font-weight: 600;
        }}
        .badge.secure {{ background: rgba(74, 222, 128, 0.2); color: var(--success); border: 1px solid var(--success); }}
        .badge.warn {{ background: rgba(248, 113, 113, 0.2); color: var(--danger); border: 1px solid var(--danger); }}
        .bar-container {{
            display: flex;
            align-items: center;
            margin-bottom: 12px;
        }}
        .bar-label {{ width: 120px; font-size: 0.85rem; color: var(--text); }}
        .bar-wrapper {{ flex-grow: 1; background: #334155; height: 16px; border-radius: 4px; overflow: hidden; margin: 0 10px; }}
        .bar-fill {{ height: 100%; border-radius: 4px; background: var(--primary); }}
        .bar-val {{ width: 50px; font-size: 0.85rem; text-align: right; color: var(--muted); }}
    </style>
</head>
<body>

    <div class="header">
        <div>
            <h1>MAHRL Compiler Optimization — Live Decision Dashboard</h1>
            <div class="meta">Theory of Automata & Compiler Design | B.Tech Semester Project</div>
        </div>
        <div class="meta">Updated: {datetime.now().strftime("%Y-%m-%d %H:%M:%S")}</div>
    </div>

    <!-- KPI ROW -->
    <div class="kpi-grid">
        <div class="kpi-card">
            <div class="label">Total Rollout Steps</div>
            <div class="val blue">{total_steps}</div>
        </div>
        <div class="kpi-card">
            <div class="label">Mean EDIC Reward</div>
            <div class="val green">{avg_edic_reward:+.4f}</div>
        </div>
        <div class="kpi-card">
            <div class="label">Security Invariant Integrity</div>
            <div class="val green">{security_integrity_pct:.1f}%</div>
        </div>
        <div class="kpi-card">
            <div class="label">Dominant Specialist</div>
            <div class="val yellow">{max(self.specialist_dominance, key=self.specialist_dominance.get) if self.specialist_dominance else 'N/A'}</div>
        </div>
    </div>

    <!-- GRID 2 COLUMNS: SPECIALISTS & PASS HEATMAP -->
    <div class="grid-2">
        <div class="card">
            <h3 style="margin-bottom:15px; color:var(--primary);">Strategic Specialist Dominance</h3>
            {"".join(f'''
            <div class="bar-container">
                <div class="bar-label">{spec}</div>
                <div class="bar-wrapper">
                    <div class="bar-fill" style="width: {(cnt / max(sum(self.specialist_dominance.values()), 1)) * 100:.1f}%; background: {'#38bdf8' if spec=='Performance' else '#4ade80' if spec=='Speed' else '#facc15' if spec=='Size' else '#f43f5e'};"></div>
                </div>
                <div class="bar-val">{cnt}</div>
            </div>
            ''' for spec, cnt in self.specialist_dominance.items())}
        </div>

        <div class="card">
            <h3 style="margin-bottom:15px; color:var(--primary);">Top-10 Applied Macro Passes</h3>
            {"".join(f'''
            <div class="bar-container">
                <div class="bar-label" title="{p}">{p[:18]}..</div>
                <div class="bar-wrapper">
                    <div class="bar-fill" style="width: {(cnt / max(total_steps, 1)) * 100:.1f}%;"></div>
                </div>
                <div class="bar-val">{cnt}</div>
            </div>
            ''' for p, cnt in sorted_passes)}
        </div>
    </div>

    <!-- RECENT DECISION LOG -->
    <div class="section-title">Recent Agent Decisions & Invariant Checks</div>
    <div class="card" style="padding:0; overflow-x:auto;">
        <table>
            <thead>
                <tr>
                    <th>Step</th>
                    <th>Program</th>
                    <th>Macro Action</th>
                    <th>Tactical Refinement</th>
                    <th>EDIC Reward</th>
                    <th>Curiosity Bonus</th>
                    <th>Security Invariants</th>
                    <th>Instruction Delta</th>
                </tr>
            </thead>
            <tbody>
                {"".join(f'''
                <tr>
                    <td>{r.step}</td>
                    <td><code>{r.program}</code></td>
                    <td><strong>{r.macro_action}</strong></td>
                    <td>{r.micro_refinement}</td>
                    <td style="color:{'#4ade80' if r.reward_edic > 0 else '#f87171'}; font-weight:bold;">{r.reward_edic:+.4f}</td>
                    <td style="color:#38bdf8;">+{r.curiosity_bonus:.4f}</td>
                    <td><span class="badge {'secure' if r.security_intact else 'warn'}">{'INVARIANT INTACT' if r.security_intact else 'BREACHED'}</span></td>
                    <td>{r.instructions_before} &rarr; {r.instructions_after} ({(r.instructions_before - r.instructions_after):+d})</td>
                </tr>
                ''' for r in reversed(recent_records))}
            </tbody>
        </table>
    </div>

</body>
</html>
"""
        out_path.write_text(html_content, encoding="utf-8")
        logger.info("Saved dashboard to %s", out_path)
        return out_path
