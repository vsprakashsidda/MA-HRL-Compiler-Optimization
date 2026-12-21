"""
edic_calculator.py — Estimated Dynamic Instruction Count (EDIC) & Static BFI Profiling.

Implements the deterministic, zero-noise EDIC reward system described in:
  - Merged_Final_Submission.html
  - Project_Review_Presentation.html
  - final_architecture_abstract.html

Core Purpose:
  Replaces slow, noisy physical CPU cycle timing (which has high statistical variance
  and multi-second execution delays) with LLVM static Block Frequency Information (BFI).
  Accelerates RL training iterations by over 100x while providing 100% deterministic,
  zero-variance reward feedback.
"""

from __future__ import annotations

import logging
import math
import re
import subprocess
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple

logger = logging.getLogger(__name__)


@dataclass
class BlockProfile:
    name: str
    instruction_count: int
    loop_depth: int
    estimated_frequency: float
    instructions: List[str] = field(default_factory=list)
    memory_ops: int = 0
    arithmetic_ops: int = 0
    control_ops: int = 0

    @property
    def dynamic_instruction_count(self) -> float:
        return self.instruction_count * self.estimated_frequency


@dataclass
class EDICResult:
    total_edic: float
    hot_path_edic: float
    cold_path_edic: float
    memory_edic: float
    arithmetic_edic: float
    control_edic: float
    total_static_instructions: int
    num_blocks: int
    max_frequency: float
    hot_blocks_count: int
    block_profiles: Dict[str, BlockProfile] = field(default_factory=dict)
    code_size_bytes: int = 0
    l1_cache_overflow: bool = False
    cache_penalty: float = 0.0

    @property
    def hot_path_ratio(self) -> float:
        """Percentage of total dynamic execution happening in hot blocks."""
        return (self.hot_path_edic / max(self.total_edic, 1e-6)) * 100.0

    @property
    def exceeds_l1_cache(self) -> bool:
        """Checks if total code size or hot loop unroll violates the 32 KB L1 Instruction Cache boundary."""
        return self.l1_cache_overflow or (self.code_size_bytes > 32768)


class EDICCalculator:
    """
    Computes Estimated Dynamic Instruction Count (EDIC) using Static Block Frequency Info (BFI).

    Mathematical Foundation:
      EDIC = Sum_{B in Blocks} ( Frequency(B) * |B| )

      Where:
        - Frequency(B) = Exact BFI from `opt -passes="print<block-freq>"` when available,
                         or mathematically estimated as (LoopTripMultiplier ^ LoopDepth(B))
        - LoopTripMultiplier = 10.0 (standard LLVM BFI default loop iteration model)
        - 32 KB Threshold Check: Discourages excessive loop unrolling exceeding CPU L1 Instruction Cache.
    """

    MEMORY_OPS = {"load", "store", "alloca", "getelementptr", "atomicrmw", "cmpxchg"}
    ARITHMETIC_OPS = {
        "add", "sub", "mul", "udiv", "sdiv", "urem", "srem",
        "fadd", "fsub", "fmul", "fdiv", "frem", "and", "or", "xor", "shl", "lshr", "ashr"
    }
    CONTROL_OPS = {"br", "switch", "ret", "invoke", "call", "indirectbr"}

    L1_ICACHE_SIZE_BYTES = 32 * 1024  # 32 KB L1 Instruction Cache
    BYTES_PER_INSTRUCTION = 4          # Estimated machine instruction size

    def __init__(self, loop_trip_multiplier: float = 10.0) -> None:
        self.loop_trip_multiplier = loop_trip_multiplier

    def _extract_bfi_via_opt(self, ir_path: Path) -> Optional[Dict[str, float]]:
        """
        Runs `opt -passes="print<block-freq>" -disable-output <ir_path>`
        to extract LLVM's official static Block Frequency Information (BFI).
        """
        try:
            from ..config import OPT
            if not OPT.exists():
                return None

            cmd = [
                str(OPT),
                "-passes=print<block-freq>",
                "-disable-output",
                str(ir_path)
            ]
            res = subprocess.run(cmd, capture_output=True, text=True, timeout=10)
            output = res.stderr if res.stderr else res.stdout
            if not output:
                return None
            return self._parse_opt_bfi_output(output)
        except Exception as e:
            logger.debug(f"opt print<block-freq> analysis failed: {e}")
            return None

    def _parse_opt_bfi_output(self, output: str) -> Dict[str, float]:
        """
        Parses LLVM's print<block-freq> text output into a map of block_name -> frequency.
        Format typically looks like:
          block-frequency-info: <func>
           - <block>: float = <frequency>, int = <count>
        """
        bfi_map: Dict[str, float] = {}
        current_func: Optional[str] = None
        func_re = re.compile(r"block-frequency-info:\s*([a-zA-Z0-9_.]+)")
        block_re = re.compile(r"^\s*-\s*([a-zA-Z0-9_.]+):\s*float\s*=\s*([0-9.e+-]+)")

        for line in output.splitlines():
            m_func = func_re.search(line)
            if m_func:
                current_func = m_func.group(1)
                continue
            m_block = block_re.search(line)
            if m_block:
                block_name = m_block.group(1)
                freq_val = float(m_block.group(2))
                key = f"{current_func}_{block_name}" if current_func else block_name
                bfi_map[key] = freq_val
                bfi_map[block_name] = freq_val
        return bfi_map

    def compute_edic(self, ir_path: Path | str) -> EDICResult:
        """
        Parses the LLVM IR file, constructs CFG blocks with loop nesting depths,
        estimates block frequencies via LLVM print<block-freq> or static depth,
        applies the 32 KB L1 Instruction Cache threshold check, and calculates EDIC.
        """
        path = Path(ir_path)
        if not path.exists():
            logger.warning("IR file not found for EDIC calculation: %s", path)
            return EDICResult(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0, 0, 0.0, 0)

        content = path.read_text(encoding="utf-8", errors="replace")
        
        # 1. Attempt extracting real BFI from LLVM print<block-freq> pass
        opt_bfi = self._extract_bfi_via_opt(path)
        
        # 2. Parse basic blocks, loop depths, and frequencies
        blocks = self._parse_blocks(content, opt_bfi=opt_bfi)

        if not blocks:
            # Fallback for empty or unparseable functions: flat instruction count
            static_count = sum(1 for line in content.splitlines() if line.strip() and not line.strip().startswith(";"))
            code_bytes = static_count * self.BYTES_PER_INSTRUCTION
            return EDICResult(
                total_edic=float(static_count),
                hot_path_edic=float(static_count),
                cold_path_edic=0.0,
                memory_edic=float(static_count * 0.3),
                arithmetic_edic=float(static_count * 0.5),
                control_edic=float(static_count * 0.2),
                total_static_instructions=static_count,
                num_blocks=1,
                max_frequency=1.0,
                hot_blocks_count=1,
                code_size_bytes=code_bytes,
                l1_cache_overflow=(code_bytes > self.L1_ICACHE_SIZE_BYTES),
                cache_penalty=0.0
            )

        total_edic = 0.0
        memory_edic = 0.0
        arithmetic_edic = 0.0
        control_edic = 0.0
        total_static = 0
        max_freq = max(b.estimated_frequency for b in blocks.values()) if blocks else 1.0

        # Hot block threshold: Top 20% highest frequencies
        hot_threshold = 0.20 * max_freq
        hot_path_edic = 0.0
        cold_path_edic = 0.0
        hot_count = 0

        for b in blocks.values():
            dynamic_count = b.dynamic_instruction_count
            total_edic += dynamic_count
            memory_edic += b.memory_ops * b.estimated_frequency
            arithmetic_edic += b.arithmetic_ops * b.estimated_frequency
            control_edic += b.control_ops * b.estimated_frequency
            total_static += b.instruction_count

            if b.estimated_frequency >= hot_threshold and b.loop_depth > 0:
                hot_path_edic += dynamic_count
                hot_count += 1
            else:
                cold_path_edic += dynamic_count

        code_size_bytes = total_static * self.BYTES_PER_INSTRUCTION
        has_l1_overflow = (code_size_bytes > self.L1_ICACHE_SIZE_BYTES) or any(
            b.loop_depth > 0 and (b.instruction_count * self.BYTES_PER_INSTRUCTION > self.L1_ICACHE_SIZE_BYTES)
            for b in blocks.values()
        )

        return EDICResult(
            total_edic=round(total_edic, 2),
            hot_path_edic=round(hot_path_edic, 2),
            cold_path_edic=round(cold_path_edic, 2),
            memory_edic=round(memory_edic, 2),
            arithmetic_edic=round(arithmetic_edic, 2),
            control_edic=round(control_edic, 2),
            total_static_instructions=total_static,
            num_blocks=len(blocks),
            max_frequency=round(max_freq, 2),
            hot_blocks_count=hot_count,
            block_profiles=blocks,
            code_size_bytes=code_size_bytes,
            l1_cache_overflow=has_l1_overflow,
            cache_penalty=0.0
        )

    def compute_reward(self, before_result: EDICResult, after_result: EDICResult, step_cost: float = 0.005) -> float:
        """
        Computes the deterministic, zero-noise EDIC reduction reward with L1 Instruction Cache penalty:
            reward = (0.70 * raw_gain + 0.30 * hot_gain) - cache_penalty - step_cost

        Positive reward = code became faster (less dynamic instructions) without cache thrashing.
        Negative reward = code regressed, bloated, or unrolled past the 32 KB L1 Instruction Cache boundary.
        """
        if before_result.total_edic <= 0:
            return 0.0

        raw_gain = (before_result.total_edic - after_result.total_edic) / max(before_result.total_edic, 1e-6)
        
        # Additional hot-path emphasis: extra bonus for shrinking hot-path instructions
        hot_gain = 0.0
        if before_result.hot_path_edic > 0 and after_result.hot_path_edic > 0:
            hot_gain = (before_result.hot_path_edic - after_result.hot_path_edic) / before_result.hot_path_edic

        # Step 2: 32 KB L1 Instruction Cache threshold check
        # Prevents agent from over-unrolling loops beyond the 32 KB CPU L1 Instruction Cache boundary
        cache_penalty = 0.0

        # 1. Total code size penalty if exceeding L1 cache (32 KB)
        if after_result.code_size_bytes > self.L1_ICACHE_SIZE_BYTES:
            overflow_bytes = after_result.code_size_bytes - self.L1_ICACHE_SIZE_BYTES
            cache_penalty += (overflow_bytes / self.L1_ICACHE_SIZE_BYTES) * 0.25

        # 2. Individual loop block unroll penalty:
        # If an individual unrolled loop block exceeds L1 capacity, it causes direct instruction cache thrashing
        for b in after_result.block_profiles.values():
            if b.loop_depth > 0:
                block_bytes = b.instruction_count * self.BYTES_PER_INSTRUCTION
                if block_bytes > self.L1_ICACHE_SIZE_BYTES:
                    loop_overflow = block_bytes - self.L1_ICACHE_SIZE_BYTES
                    cache_penalty += (loop_overflow / self.L1_ICACHE_SIZE_BYTES) * 0.15

        after_result.cache_penalty = round(cache_penalty, 4)
        after_result.l1_cache_overflow = (cache_penalty > 0.0)

        # Composite reward: 70% total EDIC reduction + 30% hot-path EDIC reduction - cache penalty - step cost
        composite_gain = 0.70 * raw_gain + 0.30 * hot_gain - cache_penalty
        return float(composite_gain - step_cost)

    def _parse_blocks(self, content: str, opt_bfi: Optional[Dict[str, float]] = None) -> Dict[str, BlockProfile]:
        """Parses basic blocks, detects loop depths and opcodes from LLVM IR text."""
        blocks: Dict[str, BlockProfile] = {}
        lines = content.splitlines()

        current_func: Optional[str] = None
        current_block: str = "entry"
        block_instrs: List[str] = []
        loop_depth = 0

        # Loop keywords and metadata patterns
        block_label_re = re.compile(r"^([a-zA-Z0-9_.]+):\s*(;.*)?$")

        for line in lines:
            stripped = line.strip()
            if not stripped or stripped.startswith(";"):
                continue

            if stripped.startswith("define "):
                current_func = stripped.split("@")[1].split("(")[0] if "@" in stripped else "main"
                current_block = f"{current_func}_entry"
                block_instrs = []
                loop_depth = 0
                continue

            if stripped == "}":
                if block_instrs and current_func:
                    self._commit_block(blocks, current_block, block_instrs, loop_depth, opt_bfi=opt_bfi)
                current_func = None
                block_instrs = []
                loop_depth = 0
                continue

            if current_func is None:
                continue

            # Check for loop depth indicators in LLVM IR
            if "llvm.loop" in stripped or "!llvm.loop" in stripped:
                loop_depth = max(1, loop_depth)
            if "for.body" in stripped or "while.body" in stripped or "loop.body" in stripped:
                loop_depth = max(1, loop_depth)
            if "for.inc" in stripped or "while.cond" in stripped or "loop.header" in stripped:
                loop_depth = max(1, loop_depth)

            # Check block label
            label_match = block_label_re.match(stripped)
            if label_match:
                if block_instrs:
                    self._commit_block(blocks, current_block, block_instrs, loop_depth, opt_bfi=opt_bfi)
                    block_instrs = []
                lbl = label_match.group(1)
                current_block = f"{current_func}_{lbl}"
                
                # Check if block name signals loop
                if any(k in lbl.lower() for k in ["loop", "for", "while", "body", "inner"]):
                    loop_depth = max(1, loop_depth)
                elif any(k in lbl.lower() for k in ["exit", "end", "ret"]):
                    loop_depth = max(0, loop_depth - 1)
                continue

            # Instruction line
            block_instrs.append(stripped)

        if block_instrs and current_func:
            self._commit_block(blocks, current_block, block_instrs, loop_depth, opt_bfi=opt_bfi)

        return blocks

    def _commit_block(
        self,
        blocks: Dict[str, BlockProfile],
        block_name: str,
        instrs: List[str],
        loop_depth: int,
        opt_bfi: Optional[Dict[str, float]] = None,
    ) -> None:
        """Creates a BlockProfile and estimates its execution frequency."""
        op_re = re.compile(r"^\s*(?:%[a-zA-Z0-9_.]+\s*=\s*)?([a-zA-Z0-9_.]+)")
        mem_count = 0
        arith_count = 0
        ctrl_count = 0

        for inst in instrs:
            m = op_re.match(inst)
            if m:
                opcode = m.group(1).lower()
                if opcode in self.MEMORY_OPS:
                    mem_count += 1
                elif opcode in self.ARITHMETIC_OPS:
                    arith_count += 1
                elif opcode in self.CONTROL_OPS:
                    ctrl_count += 1

        # Use LLVM BFI from opt if available, otherwise apply mathematical formula: (10.0 ^ loop_depth)
        freq = None
        if opt_bfi:
            if block_name in opt_bfi:
                freq = opt_bfi[block_name]
            else:
                short_lbl = block_name.split("_", 1)[-1]
                if short_lbl in opt_bfi:
                    freq = opt_bfi[short_lbl]

        if freq is None:
            freq = float(self.loop_trip_multiplier ** loop_depth)

        blocks[block_name] = BlockProfile(
            name=block_name,
            instruction_count=len(instrs),
            loop_depth=loop_depth,
            estimated_frequency=freq,
            instructions=instrs,
            memory_ops=mem_count,
            arithmetic_ops=arith_count,
            control_ops=ctrl_count,
        )
        """Creates a BlockProfile and estimates its execution frequency."""
        op_re = re.compile(r"^\s*(?:%[a-zA-Z0-9_.]+\s*=\s*)?([a-zA-Z0-9_.]+)")
        mem_count = 0
        arith_count = 0
        ctrl_count = 0

        for inst in instrs:
            m = op_re.match(inst)
            if m:
                opcode = m.group(1).lower()
                if opcode in self.MEMORY_OPS:
                    mem_count += 1
                elif opcode in self.ARITHMETIC_OPS:
                    arith_count += 1
                elif opcode in self.CONTROL_OPS:
                    ctrl_count += 1

        # LLVM BFI standard: frequency scales by (loop_trip_multiplier ^ loop_depth)
        freq = float(self.loop_trip_multiplier ** loop_depth)

        blocks[block_name] = BlockProfile(
            name=block_name,
            instruction_count=len(instrs),
            loop_depth=loop_depth,
            estimated_frequency=freq,
            instructions=instrs,
            memory_ops=mem_count,
            arithmetic_ops=arith_count,
            control_ops=ctrl_count,
        )
