
from typing import List, Dict
import random

# Tactical passes that can be used to refine any Macro strategy
MICRO_PASSES = [
    "function(dce)",
    "function(instcombine<no-verify-fixpoint>)",
    "function(simplifycfg)",
    "function(early-cse)",
    "function(reassociate)",
    "function(sccp)"
]

# Step 4 Upgrade: Discrete Parameter Bins for Modern LLVM PassManager
LOOP_UNROLL_BINS = [2, 4, 8]
INLINE_THRESHOLD_BINS = [50, 250, 500]

class MicroRefiner:
    """
    Handles the refinement of a Macro action into a specific pass sequence.
    Now includes Parameter Tuning for 'Super-Human' optimization with discrete bins (Step 4).
    """
    
    @staticmethod
    def apply_refinement(macro_seq: List[str], micro_action: int) -> List[str]:
        """
        Micro Actions:
        0-5:   Insert tactical MICRO_PASS at the BEGINNING
        6-11:  Insert tactical MICRO_PASS at the END
        12-14: Tune UNROLL: Set or inject loop-unroll with discrete count <2>, <4>, or <8>
        15-17: Tune INLINE: Set or inject inline with discrete threshold <50>, <250>, or <500>
        18:    Reverse sequence
        19:    Identity (Do nothing)
        """
        refined = list(macro_seq)
        
        # Insertion
        if 0 <= micro_action <= 5:
            refined.insert(0, MICRO_PASSES[micro_action])
        elif 6 <= micro_action <= 11:
            refined.append(MICRO_PASSES[micro_action - 6])
            
        # Parameter Tuning: Unroll (Step 4 Discrete Bins: [count=2, count=4, count=8])
        elif 12 <= micro_action <= 14:
            count = LOOP_UNROLL_BINS[micro_action - 12]
            applied = False
            for i, p in enumerate(refined):
                if "loop-unroll" in p:
                    refined[i] = f"function(loop-unroll<count={count}>)"
                    applied = True
                    break
            if not applied:
                refined.append(f"function(loop-unroll<count={count}>)")
                    
        # Parameter Tuning: Inlining (Step 4 Discrete Bins: [threshold=50, threshold=250, threshold=500])
        elif 15 <= micro_action <= 17:
            threshold = INLINE_THRESHOLD_BINS[micro_action - 15]
            applied = False
            for i, p in enumerate(refined):
                if "inline" in p:
                    refined[i] = f"inline<threshold={threshold}>"
                    applied = True
                    break
            if not applied:
                refined.append(f"inline<threshold={threshold}>")
                    
        elif micro_action == 18:
            refined.reverse()
            
        return refined

NUM_MICRO_ACTIONS = 20
