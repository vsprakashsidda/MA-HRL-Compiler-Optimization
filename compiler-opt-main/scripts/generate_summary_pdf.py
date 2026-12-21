#!/usr/bin/env python3
"""
Generate SUMMARY.pdf for the MA-HRL Compiler Optimization Project.
Saves directly into the root project folder.
"""

import os
import sys
from pathlib import Path
from reportlab.lib.pagesizes import letter
from reportlab.lib import colors
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, PageBreak, KeepTogether, HRFlowable
)
from reportlab.pdfgen import canvas

from pathlib import Path
OUTPUT_PDF = str(Path(__file__).resolve().parent.parent.parent / "SUMMARY.pdf")

class NumberedCanvas(canvas.Canvas):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self._saved_page_states = []

    def showPage(self):
        self._saved_page_states.append(dict(self.__dict__))
        self._startPage()

    def save(self):
        num_pages = len(self._saved_page_states)
        for state in self._saved_page_states:
            self.__dict__.update(state)
            self.draw_page_decorations(num_pages)
            super().showPage()
        super().save()

    def draw_page_decorations(self, total_pages):
        self.saveState()
        # Header (Pages > 1)
        if self._pageNumber > 1:
            self.setFont("Helvetica-Bold", 8)
            self.setFillColor(colors.HexColor("#0284c7"))
            self.drawString(54, 755, "MA-HRL COMPILER OPTIMIZATION")
            self.setFont("Helvetica", 8)
            self.setFillColor(colors.HexColor("#64748b"))
            self.drawString(195, 755, "|  Project Summary & Architecture Explained from Scratch")
            self.setStrokeColor(colors.HexColor("#cbd5e1"))
            self.setLineWidth(0.5)
            self.line(54, 748, 558, 748)

        # Footer
        self.setFont("Helvetica", 8)
        self.setFillColor(colors.HexColor("#64748b"))
        self.drawString(54, 34, "Confidential & Academic Research — Autonomous Compiler Optimization")
        page_str = f"Page {self._pageNumber} of {total_pages}"
        self.drawRightString(558, 34, page_str)
        self.setStrokeColor(colors.HexColor("#e2e8f0"))
        self.setLineWidth(0.5)
        self.line(54, 44, 558, 44)
        self.restoreState()

def build_pdf():
    doc = SimpleDocTemplate(
        OUTPUT_PDF,
        pagesize=letter,
        leftMargin=54,
        rightMargin=54,
        topMargin=54,
        bottomMargin=54
    )

    styles = getSampleStyleSheet()

    # Custom styles
    title_style = ParagraphStyle(
        "CoverTitle",
        parent=styles["Normal"],
        fontName="Helvetica-Bold",
        fontSize=23,
        leading=28,
        textColor=colors.HexColor("#0f172a")
    )
    subtitle_style = ParagraphStyle(
        "CoverSubtitle",
        parent=styles["Normal"],
        fontName="Helvetica",
        fontSize=12,
        leading=16,
        textColor=colors.HexColor("#0369a1")
    )
    meta_style = ParagraphStyle(
        "MetaText",
        parent=styles["Normal"],
        fontName="Helvetica",
        fontSize=9,
        leading=13,
        textColor=colors.HexColor("#475569")
    )
    h1_style = ParagraphStyle(
        "Header1",
        parent=styles["Normal"],
        fontName="Helvetica-Bold",
        fontSize=14,
        leading=18,
        textColor=colors.HexColor("#0f172a"),
        spaceBefore=14,
        spaceAfter=6
    )
    h2_style = ParagraphStyle(
        "Header2",
        parent=styles["Normal"],
        fontName="Helvetica-Bold",
        fontSize=11,
        leading=15,
        textColor=colors.HexColor("#0369a1"),
        spaceBefore=10,
        spaceAfter=4
    )
    body_style = ParagraphStyle(
        "Body",
        parent=styles["Normal"],
        fontName="Helvetica",
        fontSize=9.5,
        leading=14,
        textColor=colors.HexColor("#334155"),
        spaceAfter=6
    )
    callout_style = ParagraphStyle(
        "Callout",
        parent=styles["Normal"],
        fontName="Helvetica-Oblique",
        fontSize=9.5,
        leading=14,
        textColor=colors.HexColor("#0f172a")
    )
    code_style = ParagraphStyle(
        "CodeText",
        parent=styles["Normal"],
        fontName="Courier",
        fontSize=8.5,
        leading=11.5,
        textColor=colors.HexColor("#0f172a")
    )
    table_cell = ParagraphStyle(
        "TableCell",
        parent=styles["Normal"],
        fontName="Helvetica",
        fontSize=8.5,
        leading=11.5,
        textColor=colors.HexColor("#1e293b")
    )
    table_header = ParagraphStyle(
        "TableHeader",
        parent=styles["Normal"],
        fontName="Helvetica-Bold",
        fontSize=8.5,
        leading=11.5,
        textColor=colors.HexColor("#ffffff")
    )

    story = []

    # -------------------------------------------------------------
    # COVER / HEADER BANNER
    # -------------------------------------------------------------
    story.append(Paragraph("MA-HRL Compiler Optimization", title_style))
    story.append(Spacer(1, 4))
    story.append(Paragraph("Executive Summary & First-Principles Architecture Guide", subtitle_style))
    story.append(Spacer(1, 6))
    story.append(Paragraph("<b>Target Audience:</b> Open to all technical backgrounds | <b>Codebase:</b> Python 3.13, PyTorch, LLVM Clang, CustomTkinter", meta_style))
    story.append(Spacer(1, 8))
    story.append(HRFlowable(width="100%", thickness=1.5, color=colors.HexColor("#0284c7"), spaceAfter=12))

    # -------------------------------------------------------------
    # 1. WHAT IS THIS PROJECT? (THE CORE PROBLEM)
    # -------------------------------------------------------------
    story.append(Paragraph("1. The Core Problem: The \"One-Size-Fits-All\" Flaw in Modern Compilers", h1_style))
    story.append(Paragraph(
        "When you write code in C or C++, a computer CPU cannot read it directly. A <b>compiler</b> (such as Apple or Google's <i>Clang/LLVM</i>) acts as the master translator, converting high-level human logic into raw binary instructions (1s and 0s). While translating, the compiler applies transformations called <b>passes</b> to optimize the code—making it execute faster, use less memory, and consume less battery.",
        body_style
    ))
    story.append(Paragraph(
        "Modern compilers rely on optimization flags like <b><code>-O2</code></b> and <b><code>-O3</code></b>. However, <code>-O3</code> applies a <b>fixed, rigid list of ~70 to 100 passes in a hardcoded sequence</b> for every single program in the world.",
        body_style
    ))

    # Kitchen Analogy Callout Box
    analogy_html = "<b>The Kitchen Analogy:</b> Imagine a restaurant chef who cooks <i>every single dish</i>—steak, pasta, soup, sushi, and cake—using the exact same fixed sequence of steps: <i>Boil &rarr; Deep Fry &rarr; Freeze &rarr; Bake</i>. It might work fine for french fries, but it completely destroys the sushi. Similarly, running fixed loop unrolling and vectorization on control-heavy databases or stencils often <b>slows code down</b> by polluting CPU instruction caches."
    analogy_p = Paragraph(analogy_html, callout_style)
    analogy_table = Table([[analogy_p]], colWidths=[504])
    analogy_table.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,-1), colors.HexColor("#f0f9ff")),
        ('BORDER', (0,0), (-1,-1), 1, colors.HexColor("#bae6fd")),
        ('LEFTPADDING', (0,0), (-1,-1), 12),
        ('RIGHTPADDING', (0,0), (-1,-1), 12),
        ('TOPPADDING', (0,0), (-1,-1), 8),
        ('BOTTOMPADDING', (0,0), (-1,-1), 8),
    ]))
    story.append(analogy_table)
    story.append(Spacer(1, 10))

    story.append(Paragraph(
        "This is known in computer science as the <b>Phase-Ordering Problem</b>. Changing the order of passes changes the outcome completely: applying Pass A before Pass B can yield a +30% speedup, but applying Pass B before Pass A can cause a regression. With over 100 compiler passes, testing all permutations requires exploring over <b>10<sup>20</sup> combinations</b>—more than the grains of sand on Earth.",
        body_style
    ))

    # -------------------------------------------------------------
    # 2. THE SOLUTION: AN AI THAT CUSTOM-COOKS OPTIMIZATIONS
    # -------------------------------------------------------------
    story.append(Paragraph("2. The Solution: Multi-Agent Hierarchical Reinforcement Learning", h1_style))
    story.append(Paragraph(
        "Instead of forcing every program through a rigid pipeline, this project builds an <b>autonomous AI compiler agent</b> that inspects the structural control-flow graph of a specific piece of software and tailor-makes a custom optimization sequence for it. The framework introduces three core superpowers:",
        body_style
    ))

    story.append(Paragraph("Superpower 1: The \"Boss & Worker\" Hierarchy (HRL)", h2_style))
    story.append(Paragraph(
        "Rather than randomly choosing from 100+ low-level passes, decision-making is partitioned into two cooperating tiers: the <b>Strategic Manager (The Boss)</b> selects high-level macro strategies (e.g., <i>'Aggressive Loop Optimization'</i> or <i>'Scalar Cleanup'</i>), while the <b>Tactical Worker</b> fine-tunes the exact compiler flags and micro-refinements (e.g., <code>sroa</code>, <code>gvn</code>, <code>licm</code>). This reduces effective search branching from 100+ down to 37.",
        body_style
    ))

    story.append(Paragraph("Superpower 2: The \"Mental Sandbox\" (Neural World Model)", h2_style))
    story.append(Paragraph(
        "Compiling and physically measuring runtime on real CPU hardware takes hundreds of milliseconds. If the AI had to benchmark every trial on silicon, training would take months. We construct a <b>GNN-based World Model V8.5</b> with <i>Residual Scale Correction</i>. Before applying a pass to the real program, the AI simulates the action inside its latent neural imagination, predicting execution cycles and memory spikes to discard harmful moves beforehand.",
        body_style
    ))

    story.append(Paragraph("Superpower 3: Objective Specialists & Green AI", h2_style))
    story.append(Paragraph(
        "Different hardware architectures require fundamentally different compiler policies: the <b>Speed Specialist</b> targets Intel x86-64 Tiger Lake desktop cores for maximum throughput, while the <b>Embedded Specialist</b> optimizes for ARM Cortex-M33 microcontrollers (smartwatches and IoT devices) where Flash code size and microwatts of battery power are critical. All training was constrained to CPU on an everyday consumer laptop, keeping total carbon emissions below 1 kg CO<sub>2</sub>.",
        body_style
    ))

    # -------------------------------------------------------------
    # 3. EMPIRICAL BENCHMARK RESULTS
    # -------------------------------------------------------------
    story.append(Paragraph("3. Empirical Benchmark Verification", h1_style))
    story.append(Paragraph(
        "The system was evaluated against standard compiler levels across 62 held-out benchmarks from 21 diverse suites spanning tiny math kernels to 250,000-instruction industrial engines (SQLite, LZ4, yyjson):",
        body_style
    ))

    # Benchmark results table
    t_data = [
        [
            Paragraph("Optimization Strategy", table_header),
            Paragraph("Avg Speedup vs -O2", table_header),
            Paragraph("Avg Speedup vs -O3", table_header),
            Paragraph("ARM Code Size", table_header),
            Paragraph("Security & Correctness", table_header)
        ],
        [
            Paragraph("Baseline Clang -O0", table_cell),
            Paragraph("Baseline (0.0%)", table_cell),
            Paragraph("Severe Lag (-65%)", table_cell),
            Paragraph("Bloated (100%)", table_cell),
            Paragraph("100% Invariant Pass", table_cell)
        ],
        [
            Paragraph("Clang -O2 (Standard)", table_cell),
            Paragraph("Baseline (0.0%)", table_cell),
            Paragraph("-3.2% vs -O3", table_cell),
            Paragraph("Moderate Density", table_cell),
            Paragraph("100% Invariant Pass", table_cell)
        ],
        [
            Paragraph("Clang -O3 (Max Speed)", table_cell),
            Paragraph("+3.2% vs -O2", table_cell),
            Paragraph("Baseline (0.0%)", table_cell),
            Paragraph("+8.4% Code Bloat", table_cell),
            Paragraph("100% Invariant Pass", table_cell)
        ],
        [
            Paragraph("<b>MA-HRL AI Agent (Ours)</b>", table_cell),
            Paragraph("<b>+26.43% Faster</b>", table_cell),
            Paragraph("<b>+11.45% Faster</b>", table_cell),
            Paragraph("<b>-14.2% to -25.2%</b>", table_cell),
            Paragraph("<b>100% Preserved (0 Bugs)</b>", table_cell)
        ]
    ]

    res_table = Table(t_data, colWidths=[130, 95, 95, 90, 94])
    res_table.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,0), colors.HexColor("#0f172a")),
        ('GRID', (0,0), (-1,-1), 0.5, colors.HexColor("#cbd5e1")),
        ('BACKGROUND', (0,-1), (-1,-1), colors.HexColor("#ecfdf5")),
        ('TOPPADDING', (0,0), (-1,-1), 4),
        ('BOTTOMPADDING', (0,0), (-1,-1), 4),
        ('LEFTPADDING', (0,0), (-1,-1), 6),
        ('RIGHTPADDING', (0,0), (-1,-1), 6),
    ]))
    story.append(res_table)
    story.append(Spacer(1, 14))

    # -------------------------------------------------------------
    # 4. HOW THE SYSTEM RUNS & HOW TO TRAIN FROM SCRATCH
    # -------------------------------------------------------------
    story.append(Paragraph("4. How the Desktop App Runs & How the AI is Trained", h1_style))
    story.append(Paragraph(
        "<b>The Desktop Monitor (<code>HRL_Compiler_Optimizer.exe</code>):</b><br/>"
        "The standalone application provides an interactive terminal monitor that visually streams the optimizer's decisions. When you select a program (e.g., <code>stencil_0169.c</code> or <code>sqlite3.c</code>), the app cycles through four phases: <i>Compiling to IR</i> &rarr; <i>Applying Passes</i> (showing passes color-coded: <font color='#10b981'><b>REDUCED</b></font> for dead code, <font color='#ef4444'><b>EXPANDED</b></font> for loop rotations that unlock future vectorization, and <font color='#a855f7'><b>VECTORIZED</b></font> for SIMD) &rarr; <i>Measuring Runtime</i> &rarr; <i>Complete</i>.",
        body_style
    ))

    story.append(Paragraph(
        "<b>Where the AI Model Checkpoints Live:</b><br/>"
        "All trained neural network weights reside in <code>compiler-opt-main/models/</code>:<br/>"
        "&bull; <code>hrl_v6_secure_final.pth</code> (12.37 MB): Production multi-agent hierarchical policy with Mamba history memory, Centralized Joint Critic, and Curiosity modules.<br/>"
        "&bull; <code>ppo_compiler_opt.zip</code> (345 KB): Baseline single-agent comparison checkpoint.",
        body_style
    ))

    story.append(Paragraph("Training the Model from Scratch (Step-by-Step)", h2_style))
    story.append(Paragraph(
        "To train a brand-new model from scratch on your own machine without pre-existing checkpoints, execute the following commands in PowerShell:",
        body_style
    ))

    # Code Box
    cmd_text = (
        "# 1. Enter the compiler engine workspace\n"
        "cd compiler-opt-main\n\n"
        "# 2. Launch the Hierarchical RL Agent training loop (CPU-friendly)\n"
        "python scripts/train_hrl_v6.py `\n"
        "  --name my_new_model `\n"
        "  --timesteps 1024 `\n"
        "  --rollout_steps 64 `\n"
        "  --batch_size 16 `\n"
        "  --ppo_epochs 4 `\n"
        "  --reward_mode edic `\n"
        "  --enable_security_baseline `\n"
        "  --use_edic `\n"
        "  --use_curiosity `\n"
        "  --history_encoder mamba `\n"
        "  --device cpu\n\n"
        "# 3. Benchmark the newly trained policy against Clang -O3\n"
        "python scripts/evaluate_generalization.py\n\n"
        "# 4. Launch the dedicated Desktop GUI to view live pass execution\n"
        "& \"..\\HRL_Compiler_Optimizer.exe\""
    )
    code_p = Paragraph(cmd_text.replace("\n", "<br/>").replace(" ", "&nbsp;"), code_style)
    code_table = Table([[code_p]], colWidths=[504])
    code_table.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,-1), colors.HexColor("#f8fafc")),
        ('BORDER', (0,0), (-1,-1), 1, colors.HexColor("#e2e8f0")),
        ('LEFTPADDING', (0,0), (-1,-1), 10),
        ('RIGHTPADDING', (0,0), (-1,-1), 10),
        ('TOPPADDING', (0,0), (-1,-1), 8),
        ('BOTTOMPADDING', (0,0), (-1,-1), 8),
    ]))
    story.append(code_table)
    story.append(Spacer(1, 10))

    # Summary box
    summary_html = (
        "<b>Summary Takeaway:</b> By combining Graph Neural Networks (to read code structure), a Neural World Model (to imagine pass consequences), and Hierarchical Reinforcement Learning (to divide strategy from tactics), this project breaks the 30-year bottleneck of rigid compiler pipelines—delivering measurable speedups and code size reductions with zero safety regressions."
    )
    summary_p = Paragraph(summary_html, body_style)
    summary_box = Table([[summary_p]], colWidths=[504])
    summary_box.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,-1), colors.HexColor("#f1f5f9")),
        ('BORDER', (0,0), (-1,-1), 1, colors.HexColor("#cbd5e1")),
        ('LEFTPADDING', (0,0), (-1,-1), 10),
        ('RIGHTPADDING', (0,0), (-1,-1), 10),
        ('TOPPADDING', (0,0), (-1,-1), 8),
        ('BOTTOMPADDING', (0,0), (-1,-1), 8),
    ]))
    story.append(summary_box)

    doc.build(story, canvasmaker=NumberedCanvas)
    print(f"[SUCCESS] Generated SUMMARY.pdf successfully at: {OUTPUT_PDF}")

if __name__ == "__main__":
    build_pdf()
