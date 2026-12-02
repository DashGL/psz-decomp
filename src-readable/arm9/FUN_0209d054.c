// FUN_0209d054 - readable. matched: src/arm9/FUN_0209d054.c
/* Count set bits in the 2-bit slice for (cat_idx [0..19], slot_idx [0..3]). */
#include <psz_world_fx.h>

s32 KillTracker_GetCategorySlotCount(KillTracker *tracker, s32 cat_idx, s32 slot_idx)
{
    s32 total_hits = 0;

    if (tracker->slot_bits && cat_idx >= 0 && cat_idx < KILL_TRACKER_CATEGORY_COUNT
        && slot_idx >= 0 && slot_idx < KILL_TRACKER_SLOTS_PER_CAT) {
        s32 cur_val = 0;
        s32 cur_bit = KILL_TRACKER_CAT_BIT_STRIDE * cat_idx
                      + KILL_TRACKER_BITS_PER_SLOT * slot_idx;
        s32 step_idx;

        for (step_idx = 0; step_idx < KILL_TRACKER_BITS_PER_SLOT; step_idx++, cur_bit++) {
            if (BitSet_GetBit(tracker->slot_bits, &cur_val, cur_bit) && cur_val)
                total_hits++;
        }
    }
    return total_hits;
}
