// FUN_0209d018 - readable. matched: src/arm9/FUN_0209d018.c
/* Count how many of the 2 bits are set for block_idx [0..19] in the block BitSet. */
#include <psz_world_fx.h>

s32 KillTracker_GetBlockCount(KillTracker *tracker, s32 block_idx)
{
    s32 total_hits = 0;

    if (tracker->block_bits && block_idx >= 0 && block_idx < KILL_TRACKER_CATEGORY_COUNT) {
        s32 cur_val = 0;
        s32 cur_bit = KILL_TRACKER_BITS_PER_SLOT * block_idx;
        s32 step_idx;

        for (step_idx = 0; step_idx < KILL_TRACKER_BITS_PER_SLOT; step_idx++, cur_bit++) {
            if (BitSet_GetBit(tracker->block_bits, &cur_val, cur_bit) && cur_val)
                total_hits++;
        }
    }
    return total_hits;
}
