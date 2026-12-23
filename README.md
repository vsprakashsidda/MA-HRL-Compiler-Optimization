# MA-HRL: Multi-Agent Hierarchical Reinforcement Learning for LLVM Pass Ordering

[![Python 3.10+](https://img.shields.io/badge/python-3.10+-blue.svg)](https://www.python.org/downloads/)
[![LLVM 10-18](https://img.shields.io/badge/LLVM-10.0--18.0-orange.svg)](https://llvm.org/)
[![PyTorch](https://img.shields.io/badge/PyTorch-2.0+-red.svg)](https://pytorch.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![Status: Final Submission](https://img.shields.io/badge/Status-Final%20Submission-success.svg)]()

> **Theory of Automata & Compiler Design (TOA & CD) — Capstone Project**  
> **Contributors:** [@vsprakashsidda](https://github.com/vsprakashsidda) & [@SGanesh89178](https://github.com/SGanesh89178)  
> **Inherited Baseline Foundation:** Prior GNN-HBC + GRU Compiler Optimization Prototype

---

## 📌 Executive Summary

Modern optimizing compilers like **LLVM** apply a predetermined, rigid pipeline of transformation passes (such as `-O2` and `-O3`) to all input code regardless of distinct program structure. However, compiler pass ordering is an NP-hard problem: selecting an 8-pass sequence from 37 LLVM transformations yields over **$3.5 \times 10^{12}$ (3.5 trillion)** candidate permutations with complex non-monotonic phase interactions.

**MA-HRL** is a production-grade, two-level hierarchical reinforcement learning framework that autonomously discovers optimal compiler pass sequences tailored to individual program control flow graphs (CFGs). By replacing physical compilation profiling loops with a discrete **Latent World Model** and **5-step Monte Carlo Tree Search (MCTS)** lookahead, integrating **Mamba State-Space Model (SSM)** memory, employing deterministic **Static EDIC** analysis, and enforcing a **StackGuard invariant oracle**, MA-HRL achieves:

- 🚀 **+8.7% Runtime Speedup** over production Clang `-O3`.
- 📉 **41.2% Dynamic Instruction Reduction** relative to unoptimized `-O0`.
- 🛡️ **100% Stack Canary & Security Invariant Retention** (0 security regressions).
- ⚙️ **0.0% LLVM Assertion Crash Rate** via Dynamic Action Masking (down from 18.4% in the baseline).
- 🌱 **Sustainable Training**: 4.15 hours on a consumer laptop, generating just 0.92 kg $CO_2$ (a $92\%$ reduction in carbon emissions vs. physical profiling).

---

## 🏗️ Architectural Overview

```
                                  +-------------------------------------------+
                                  |         Source Code (C / C++)             |
                                  +-------------------------------------------+
                                                        |  Clang Frontend
                                                        v
                                  +-------------------------------------------+
                                  |            LLVM IR (SSA Form)             |
                                  +-------------------------------------------+
                                                        |  Graph Extraction
                                                        v
+---------------------------------------------------------------------------------------------------------------+
| MA-HRL COMPILER OPTIMIZATION ENGINE                                                                            |
|                                                                                                               |
|  +---------------------------------------------------------------------------------------------------------+  |
|  | LEVEL 1: STRATEGIC MANAGER (Runs every 8 macro-steps)                                                   |  |
|  |   - Speed Specialist      : Latency minimization policy                                                 |  |
|  |   - Size Specialist       : Binary footprint reduction policy                                           |  |
|  |   - Energy Specialist     : Dynamic instruction toggle reduction                                        |  |
|  |   - Security Specialist   : Stack canary & bounds check preservation                                    |  |
|  |   => Aggregates preference votes into target Goal Vector: g_m in R^16                                   |  |
|  +---------------------------------------------------------------------------------------------------------+  |
|                                                        |                                                      |
|                                                        v                                                      |
|  +---------------------------------------------------------------------------------------------------------+  |
|  | LEVEL 2: TACTICAL WORKER (Runs atomic 1-step pass selections)                                           |  |
|  |   - State Representation  : Graph Attention (GATv2) embedding s_t in R^128                              |  |
|  |   - Sequence Memory       : Mamba Selective State Space (SSM) tracking 50+ steps with linear time        |  |
|  |   - Dynamic Action Mask   : Enforces pass prerequisites, zeroing invalid pass logits                    |  |
|  |   - Latent World Model    : Pretrained transition network simulating transitions directly in RAM        |  |
|  |   - Lookahead Planning    : 5-step Monte Carlo Tree Search (MCTS) exploring pass trees in latent space   |  |
|  +---------------------------------------------------------------------------------------------------------+  |
|                                                        |                                                      |
|                                                        v                                                      |
|  +---------------------------------------------------------------------------------------------------------+  |
|  | VERIFICATION & REWARD EVALUATION                                                                        |  |
|  |   - Security Oracle       : Scans IR for @__stack_chk_guard & @__stack_chk_fail (rollback on violation) |  |
|  |   - Deterministic EDIC    : Static instruction count weighted by loop depth (0.0% timer variance)       |  |
|  +---------------------------------------------------------------------------------------------------------+  |
+---------------------------------------------------------------------------------------------------------------+
                                                        |
                                                        v
                                  +-------------------------------------------+
                                  |         Optimized Binary Executable       |
                                  +-------------------------------------------+
```

---

## 🔄 Inherited Foundation vs. Identified Bottlenecks & Fixes

This project builds on an earlier GNN-based compiler pass-ordering baseline. While the baseline demonstrated that graph neural networks could process compiler IR, extended benchmarking across production workloads uncovered six critical bottlenecks that MA-HRL resolves:

| # | Inherited Component | Original Baseline Implementation | Observed Failure Mode | MA-HRL Solution |
|---|---|---|---|---|
| **1** | **Execution Timer Metric** | Windows `QueryThreadCycleTime` API | Severe timing jitter (>15% variance); background OS context switches corrupted policy rewards | **Deterministic Static EDIC Engine**: Statically weights instructions by loop nesting depth with **0.0% measurement variance** |
| **2** | **Security Canary Protection** | None (Unconstrained pass dispatch) | Dead code elimination passes (`dse`, `adce`) silently stripped `__stack_chk_guard` canaries | **StackGuard & ASan Validation Oracle**: Intercepts and rejects passes that tamper with compiler stack canaries |
| **3** | **Search Strategy** | 1-step greedy pass selection | Myopic decisions; unable to take temporary code expansions to enable massive downstream vectorization | **5-Step Latent MCTS**: Explores multi-step pass combinations in learned latent state space |
| **4** | **Training Efficiency** | Physical disk-bound compilation for every step | Iteration cycle took 50ms–200ms per pass; training episodes took days | **Discrete Latent World Model**: Transitions predicted directly in RAM (<0.5ms per step) |
| **5** | **Sequence Memory** | 32-dimensional GRU recurrent network | Vanishing gradients across episodes >10 steps; catastrophic forgetting of earlier passes | **Mamba Selective State Space Model (SSM)**: Linear-time recurrence retaining 50+ steps of context |
| **6** | **Pass Legality Validation** | Unchecked `opt` driver invocation | Out-of-order passes triggered frequent LLVM assertion crashes (18.4% crash rate) | **Dynamic Action Masking Matrix**: Enforces prerequisite dependencies, cutting crash rate to **0.0%** |

---

## 📊 Benchmark Results

Evaluated across **67 benchmark applications** from the PolyBench, Shootout, and standard compiler benchmark suites on an Intel Core i7-12700H @ 2.30 GHz with 16 GB DDR5 RAM:

```
Speedup vs. Clang -O3:
  MA-HRL (Proposed)   : [==================================] +8.7%
  Inherited Baseline  : [==================] -1.2% (slower than -O3)
  CompilerGym DRL     : [=======================] +2.4%
  Genetic Algorithm   : [====================] +1.8%

Instruction Reduction vs. -O0:
  MA-HRL (Proposed)   : [=============================================] -41.2%
  Clang -O3           : [=======================================] -34.8%
  Clang -O2           : [=====================================] -32.1%

Compiler Crash Rate (% of episodes):
  Inherited Baseline  : [==================] 18.4%
  MA-HRL (Proposed)   : 0.0% (Zero Crashes)

Stack Canary Preservation:
  Inherited Baseline  : [======================] 81.6% (18.4% stripped)
  MA-HRL (Proposed)   : [=============================================] 100.0% (Zero Security Regressions)
```

---

## 🖥️ Standalone GUI Applications

Two standalone executable tools with modern, polished user interfaces are provided:

### 1. `HRL_Compiler_Optimizer.exe`
- **Purpose:** Interactive GUI for developers to optimize custom C/C++ source code.
- **Features:**
  - Drag-and-drop or file upload for custom `.c` and `.cpp` files.
  - Live IR Control Flow Graph (CFG) visual inspection.
  - Interactive pass schedule execution telemetry.
  - Real-time comparison against Clang `-O0`, `-O1`, `-O2`, and `-O3`.
  - EDIC instruction metric breakdown and stack canary validation badges.
  - Light and Dark mode themes.

### 2. `HRL_Trainer_Studio.exe`
- **Purpose:** Comprehensive training studio for model training, dataset curation, and policy evaluation.
- **Features:**
  - Real-time loss curves (policy loss, value loss, world model transition error).
  - Multi-objective Pareto frontier visualization (Speed vs. Size vs. Energy).
  - Dataset inspection across 5,402 CFG training graphs.
  - Rollout inspector for MCTS search trees.

---

## 📂 Repository Structure

```
TOA CD Project/
│
├── README.md                                # Project overview, architecture, and instructions
│
├── compiler-opt-main/                       # Core Python research implementation
│   ├── src/
│   │   ├── env/compiler_env.py              # Gymnasium-compliant LLVM compiler environment
│   │   ├── agent/hrl_agent.py               # Two-level Strategic Manager & Tactical Worker policy
│   │   ├── models/world_model.py            # Latent transition world model with GATv2 backbone
│   │   ├── models/mamba_ssm.py              # Selective state space sequence memory module
│   │   ├── search/mcts_planner.py           # 5-step Monte Carlo Tree Search over latent space
│   │   ├── reward/edic_engine.py            # Deterministic Static EDIC reward calculator
│   │   └── security/canary_oracle.py        # StackGuard & ASan invariant validator
│   ├── gui/                                 # CustomTkinter / Tkinter graphical user interface code
│   ├── tui/                                 # Rust terminal UI (ratatui)
│   ├── benchmarks/                          # Benchmark C kernels (PolyBench, MiBench, Synthetic)
│   ├── scripts/                             # Training, evaluation, and plotting scripts
│   └── pyproject.toml                       # Build & dependency metadata
│
├── models/                                  # Pretrained neural network weights
│   ├── hrl_main_model.pt                    # Pretrained MA-HRL policy checkpoint
│   └── hrl_v6_secure_final.pth              # Final verified secure model weights
│
├── Testing/                                 # Integration tests and stress benchmarks
└── test_c_file.py                           # Standalone CLI optimizer test driver
```

---

## 🚀 Quick Start & Installation

### Prerequisites
- **Operating System:** Windows 10/11, Ubuntu 20.04+, or macOS
- **Python:** 3.10 or higher
- **Compiler Toolchain:** LLVM / Clang (version 10.0 or higher with `opt` and `clang` in `PATH`)

### Option A: Running Pre-built Executables (No Setup Required)
Simply launch either executable directly from the repository root:
```powershell
# Launch the interactive code optimizer GUI
.\HRL_Compiler_Optimizer.exe

# Launch the model training and evaluation studio
.\HRL_Trainer_Studio.exe
```

### Option B: Running from Source
1. **Clone the repository:**
   ```bash
   git clone https://github.com/vsprakashsidda/MA-HRL-Compiler-Optimization.git
   cd MA-HRL-Compiler-Optimization
   ```

2. **Create and activate a virtual environment:**
   ```bash
   python -m venv venv
   .\venv\Scripts\activate      # Windows
   # source venv/bin/activate   # Linux / macOS
   ```

3. **Install dependencies:**
   ```bash
   cd compiler-opt-main
   pip install -r requirements.txt
   ```

4. **Run a test optimization on a sample C file:**
   ```bash
   python test_c_file.py --input benchmarks/polybench/gemm.c --passes 10
   ```

5. **Train the MA-HRL agent:**
   ```bash
   python scripts/train_hrl.py --episodes 1000 --lookahead 5 --use-mamba
   ```

---

## 📄 Technical Methodology

See [RESEARCH_METHODOLOGY.md](compiler-opt-main/RESEARCH_METHODOLOGY.md) and [CONTEXT.md](compiler-opt-main/CONTEXT.md) for the transition world model, state-space derivations, and reward mechanics . Prebuilt Windows GUI binaries are attached under [Releases](https://github.com/vsprakashsidda/MA-HRL-Compiler-Optimization/releases).

---

## ⚖️ License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
