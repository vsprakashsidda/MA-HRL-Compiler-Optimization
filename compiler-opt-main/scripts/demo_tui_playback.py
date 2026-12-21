#!/usr/bin/env python3
"""
MA-HRL Real-Time Compilation Terminal UI Demo Playback
Interactive terminal interface for live LLVM pass-ordering demonstration.
"""

import sys
import time
from rich.console import Console
from rich.layout import Layout
from rich.panel import Panel
from rich.table import Table
from rich.text import Text
from rich.live import Live

BENCHMARKS = [
    {
        "file": "stencil_0169.c",
        "category": "PolyBench/Stencil",
        "scale": "Tiny",
        "baseline": 1847,
        "speedup_o3": 18.2,
        "code_size_saved": "4.1 KB",
        "carbon": "2.8 mg / 11.2 mg",
        "target_speedup": "+18.2% faster",
        "arm_density": "+18.4% target",
        "arm_code_size": "+14.2% smaller",
        "passes": [
            ("simplifycfg", 1847, 1787, -3.3, 3.3, "REDUCED", "green"),
            ("sroa", 1787, 1631, -8.7, 11.7, "REDUCED", "green"),
            ("gvn", 1631, 1428, -12.4, 22.7, "REDUCED", "green"),
            ("instcombine", 1428, 1365, -4.4, 26.1, "REDUCED", "green"),
            ("loop-rotate", 1365, 1381, 1.2, 25.2, "EXPANDED", "red"),
            ("licm", 1381, 1381, -0.0, 25.2, "REDUCED", "green"),
            ("slp-vectorizer", 1381, 1322, -4.3, 28.4, "VECTORIZED", "magenta"),
            ("dse", 1322, 1146, -13.3, 38.0, "REDUCED", "green"),
        ]
    },
    {
        "file": "pointer_chase_0076.c",
        "category": "Synthetic/Control",
        "scale": "Tiny",
        "baseline": 928,
        "speedup_o3": 27.1,
        "code_size_saved": "1.8 KB",
        "carbon": "1.4 mg / 11.2 mg",
        "target_speedup": "+27.1% faster",
        "arm_density": "+21.2% target",
        "arm_code_size": "+16.8% smaller",
        "passes": [
            ("sroa", 928, 823, -11.3, 11.3, "REDUCED", "green"),
            ("gvn", 823, 689, -16.3, 25.8, "REDUCED", "green"),
            ("instcombine", 689, 689, -0.0, 25.8, "REDUCED", "green"),
            ("dse", 689, 635, -7.8, 31.6, "REDUCED", "green"),
            ("simplifycfg", 635, 621, -2.2, 33.1, "REDUCED", "green"),
        ]
    },
    {
        "file": "sqlite3.c (VdbeExec)",
        "category": "Industrial",
        "scale": "Industrial",
        "baseline": 247602,
        "speedup_o3": 3.9,
        "code_size_saved": "88.4 KB",
        "carbon": "18.6 mg / 25.0 mg",
        "target_speedup": "+3.9% faster",
        "arm_density": "+11.5% target",
        "arm_code_size": "+8.9% smaller",
        "passes": [
            ("simplifycfg", 247602, 243371, -1.7, 1.7, "REDUCED", "green"),
            ("sroa", 243371, 222671, -8.5, 10.1, "REDUCED", "green"),
            ("gvn", 222671, 222671, -0.0, 10.1, "REDUCED", "green"),
            ("instcombine", 222671, 216663, -2.7, 12.5, "REDUCED", "green"),
            ("tailcallelim", 216663, 215489, -0.5, 13.0, "REDUCED", "green"),
            ("globalopt", 215489, 213992, -0.7, 13.6, "REDUCED", "green"),
        ]
    },
    {
        "file": "LZ4_compress.c",
        "category": "Industrial",
        "scale": "Industrial",
        "baseline": 18236,
        "speedup_o3": 8.5,
        "code_size_saved": "12.3 KB",
        "carbon": "6.2 mg / 15.0 mg",
        "target_speedup": "+8.5% faster",
        "arm_density": "+14.8% target",
        "arm_code_size": "+10.4% smaller",
        "passes": [
            ("sroa", 18236, 16574, -9.1, 9.1, "REDUCED", "green"),
            ("mem2reg", 16574, 15316, -7.6, 16.0, "REDUCED", "green"),
            ("gvn", 15316, 14732, -3.8, 19.2, "REDUCED", "green"),
            ("licm", 14732, 14732, -0.0, 19.2, "REDUCED", "green"),
            ("loop-unroll", 14732, 15466, 5.0, 15.2, "EXPANDED", "red"),
        ]
    },
    {
        "file": "correlation.c",
        "category": "PolyBench/Datamining",
        "scale": "Tiny",
        "baseline": 1306,
        "speedup_o3": 19.4,
        "code_size_saved": "3.2 KB",
        "carbon": "2.1 mg / 11.2 mg",
        "target_speedup": "+19.4% faster",
        "arm_density": "+16.2% target",
        "arm_code_size": "+15.1% smaller",
        "passes": [
            ("sroa", 1306, 1070, -18.1, 18.1, "REDUCED", "green"),
            ("gvn", 1070, 873, -18.4, 33.2, "REDUCED", "green"),
            ("loop-vectorize", 873, 843, -3.4, 35.5, "VECTORIZED", "magenta"),
            ("instcombine", 843, 821, -2.6, 37.1, "REDUCED", "green"),
            ("reassociate", 821, 820, -0.1, 37.2, "REDUCED", "green"),
        ]
    },
    {
        "file": "yyjson.c (mut_write)",
        "category": "Industrial",
        "scale": "Industrial",
        "baseline": 89021,
        "speedup_o3": 11.2,
        "code_size_saved": "24.6 KB",
        "carbon": "8.4 mg / 18.0 mg",
        "target_speedup": "+11.2% faster",
        "arm_density": "+12.9% target",
        "arm_code_size": "+9.8% smaller",
        "passes": [
            ("simplifycfg", 89021, 87143, -2.1, 2.1, "REDUCED", "green"),
            ("sroa", 87143, 83268, -4.4, 6.5, "REDUCED", "green"),
            ("gvn", 83268, 79689, -4.3, 10.5, "REDUCED", "green"),
            ("instcombine", 79689, 76011, -4.6, 14.6, "REDUCED", "green"),
        ]
    }
]

def make_gauge(title: str, val_pct: float, text_label: str, color="cyan") -> Panel:
    bar_width = 18
    filled = int(max(0, min(100, val_pct)) / 100.0 * bar_width)
    bar = "█" * filled + " " * (bar_width - filled)
    t = Text()
    t.append(f"[{bar}]  ", style=f"bold {color}")
    t.append(text_label, style="bold white")
    return Panel(t, title=f"[bold white]{title}", border_style=color)

def generate_dashboard_view(bm, pass_idx: int, status_state: str, timer_sec: int) -> Layout:
    layout = Layout()
    layout.split_column(
        Layout(name="header", size=3),
        Layout(name="gauges", size=3),
        Layout(name="body", ratio=1),
        Layout(name="footer", size=3)
    )

    # 1. Header
    h_text = Text()
    h_text.append(" HRL REAL-TIME COMPILATION  ", style="bold white on blue")
    h_text.append(f" {bm['file']} [{bm['category']}]  ", style="bold yellow")
    
    # Status Pill
    if status_state == "COMPILING TO IR":
        h_text.append(" COMPILING TO IR ", style="bold black on cyan")
    elif status_state == "APPLYING PASSES":
        h_text.append(" APPLYING PASSES ", style="bold white on green")
    elif status_state == "MEASURING RUNTIME":
        h_text.append(" MEASURING RUNTIME ", style="bold white on magenta")
    else:
        h_text.append(" COMPLETE ", style="bold black on yellow")

    timer_str = f"0:{timer_sec:02d}"
    right_pad = " " * max(1, 40 - len(h_text.plain))
    h_text.append(right_pad)
    h_text.append(timer_str, style="bold white")
    layout["header"].update(Panel(h_text, border_style="blue"))

    # Calculate active progress
    visible_passes = bm["passes"][:pass_idx]
    if visible_passes:
        cur_cumul = visible_passes[-1][4]
        cur_speedup = (cur_cumul / bm["passes"][-1][4]) * bm["speedup_o3"]
    else:
        cur_cumul = 0.0
        cur_speedup = 0.0

    # 2. Gauges
    layout["gauges"].split_row(
        Layout(name="g1", ratio=1),
        Layout(name="g2", ratio=1),
        Layout(name="g3", ratio=1),
        Layout(name="g4", ratio=1),
    )
    layout["gauges"]["g1"].update(make_gauge("INSTR REDUCTION", cur_cumul, f"{cur_cumul:.1f}%", "cyan"))
    layout["gauges"]["g2"].update(make_gauge("SPEEDUP VS -O3", cur_speedup, f"+{cur_speedup:.1f}%", "green"))
    layout["gauges"]["g3"].update(make_gauge("CODE SIZE SAVED", cur_cumul * 0.8, bm["code_size_saved"], "yellow"))
    layout["gauges"]["g4"].update(make_gauge("CARBON (MICROS)", 35.0, bm["carbon"], "magenta"))

    # 3. Body: Left table + Right sidebar
    layout["body"].split_row(
        Layout(name="left", ratio=2),
        Layout(name="right", ratio=1)
    )

    # Left: Pass Trace Table
    table = Table(title="OPTIMIZATION PASS TRACE", expand=True, border_style="cyan")
    table.add_column("#", justify="center", style="dim white", width=3)
    table.add_column("PASS", justify="left", style="bold white", width=16)
    table.add_column("BEFORE", justify="right", style="cyan", width=10)
    table.add_column("AFTER", justify="right", style="white", width=10)
    table.add_column("DELTA", justify="right", width=8)
    table.add_column("CUMUL.", justify="right", width=8)
    table.add_column("STATUS", justify="center", width=12)

    for i, p in enumerate(visible_passes, start=1):
        p_name, before, after, delta, cumul, stat, col = p
        delta_str = f"{delta:+.1f}%"
        delta_style = "green" if delta <= 0 else "red"
        stat_text = Text(stat, style=f"bold {col}")
        table.add_row(
            str(i),
            p_name,
            f"{before:,}",
            f"{after:,}",
            Text(delta_str, style=delta_style),
            f"{cumul:.1f}%",
            stat_text
        )

    layout["left"].update(Panel(table, border_style="cyan"))

    # Right: Sidebar (Benchmark, Registers, Target Arch)
    layout["right"].split_column(
        Layout(name="bm_info", ratio=1),
        Layout(name="reg_info", ratio=1),
        Layout(name="arch_info", ratio=1)
    )

    # Benchmark info
    bm_t = Text()
    bm_t.append(f"File:       {bm['file']}\n", style="bold yellow")
    bm_t.append(f"Category:   {bm['category']}\n", style="white")
    bm_t.append(f"Scale:      {bm['scale']}\n", style="cyan")
    bm_t.append(f"Baseline:   {bm['baseline']:,} instructions\n", style="white")
    bm_t.append(f"Passes:     {len(bm['passes'])} passes\n", style="green")
    layout["bm_info"].update(Panel(bm_t, title="BENCHMARK", border_style="blue"))

    # Registers & Memory
    reg_t = Text()
    reg_t.append("x86-64 (Tiger Lake Drilldown)\n", style="bold cyan")
    reg_t.append("GP Registers:  11/16 used\n", style="white")
    reg_t.append("XMM Registers: 7/16 used\n", style="white")
    reg_t.append("Spill Slots:   0\n", style="green")
    reg_t.append("ARM Cortex-M33 (Embedded)\n", style="bold yellow")
    reg_t.append("GP Registers:  11/13 (No MMU)\n", style="white")
    reg_t.append(f"Code Density:  {bm['arm_density']}\n", style="green")
    layout["reg_info"].update(Panel(reg_t, title="REGISTERS & MEMORY", border_style="green"))

    # Target Architectures
    arch_t = Text()
    arch_t.append("Host:   x86-64 Tiger Lake\n", style="dim white")
    arch_t.append(f"Target: x86-64 Tiger Lake\n", style="bold white")
    arch_t.append(f"Result: {bm['target_speedup']}\n\n", style="bold green")
    arch_t.append("Target: thumbv8m.main-none-eabi\n", style="bold yellow")
    arch_t.append(f"        Code Size: {bm['arm_code_size']}\n", style="cyan")
    layout["arch_info"].update(Panel(arch_t, title="TARGET ARCHITECTURES", border_style="magenta"))

    # 4. Footer
    f_text = Text()
    f_text.append("Model: World Model V8  |  2.6M params  |  5,402 benchmarks  |  Foveated Perception 3.66x  |  Three-Tier Hybrid Reward\n", style="dim white")
    f_text.append("MA-HRL Compiler Optimizer - Reinforcement Learning for LLVM Pass Ordering", style="bold cyan")
    layout["footer"].update(Panel(f_text, border_style="blue"))

    return layout

def main():
    console = Console()
    console.clear()
    timer = 0

    with Live(console=console, screen=True, refresh_per_second=4) as live:
        for bm in BENCHMARKS:
            # 1. Compiling to IR
            for _ in range(2):
                live.update(generate_dashboard_view(bm, 0, "COMPILING TO IR", timer))
                time.sleep(0.5)
                timer += 1

            # 2. Applying Passes one by one
            for p_i in range(1, len(bm["passes"]) + 1):
                live.update(generate_dashboard_view(bm, p_i, "APPLYING PASSES", timer))
                time.sleep(0.6)
                timer += 1

            # 3. Measuring Runtime
            for _ in range(2):
                live.update(generate_dashboard_view(bm, len(bm["passes"]), "MEASURING RUNTIME", timer))
                time.sleep(0.5)
                timer += 1

            # 4. Complete
            live.update(generate_dashboard_view(bm, len(bm["passes"]), "COMPLETE", timer))
            time.sleep(1.0)
            timer += 1

if __name__ == "__main__":
    main()
