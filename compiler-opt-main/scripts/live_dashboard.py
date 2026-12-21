"""
live_dashboard.py — CLI tool to generate and view the interactive MAHRL dashboard.

Usage:
  python scripts/live_dashboard.py --generate-demo
  python scripts/live_dashboard.py --open
"""

import argparse
import sys
import webbrowser
from pathlib import Path

# Add project root to sys.path
sys.path.insert(0, str(Path(__file__).parent.parent))

from src.utils.dashboard import OptimizationDashboard
from src.actions.macro_actions import MACRO_ACTIONS


def generate_demo_dashboard():
    dashboard = OptimizationDashboard(output_dir="logs/dashboard")

    # Populate with sample training decisions across typical benchmarks
    programs = ["gemm.c", "conv2d.c", "polybench_stencil.c", "aes_crypto.c", "sqlite3_kernel.c"]
    macros = [MACRO_ACTIONS[0][0], MACRO_ACTIONS[1][0], MACRO_ACTIONS[2][0], MACRO_ACTIONS[10][0]]
    refinements = ["Identity", "Tune Unroll <4>", "Insert DCE at start", "Tune Inline <250>"]

    import random
    instr = 1200
    for step in range(1, 41):
        prog = random.choice(programs)
        macro = random.choice(macros)
        micro = random.choice(refinements)
        perf_w = random.uniform(0.3, 0.7)
        speed_w = random.uniform(0.1, 0.3)
        size_w = random.uniform(0.1, 0.4)
        sec_w = 0.2
        weights = {"Performance": perf_w, "Speed": speed_w, "Size": size_w, "Security": sec_w}

        delta = random.randint(-5, 45)
        new_instr = max(50, instr - delta)
        reward = (instr - new_instr) / max(instr, 1) * 0.8
        curiosity = random.uniform(0.01, 0.08)

        dashboard.record_step(
            step=step,
            program=prog,
            macro_name=macro,
            micro_name=micro,
            agent_weights=weights,
            reward_edic=reward,
            curiosity_bonus=curiosity,
            security_intact=True,
            instructions_before=instr,
            instructions_after=new_instr,
        )
        instr = new_instr

    report_path = dashboard.generate_html_report()
    print(f"[Dashboard] Generated interactive dashboard at: {report_path.resolve()}")
    return report_path


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Live MAHRL Optimization Dashboard")
    parser.add_argument("--open", action="store_true", help="Open dashboard in default web browser")
    args = parser.parse_args()

    report_path = generate_demo_dashboard()
    if args.open:
        webbrowser.open(str(report_path.resolve()))
