// FUN_0209cffc - readable. matched: src/arm9/FUN_0209cffc.c
/* Return the nonnegative difference between block BitSet count and slot BitSet count. */
#include <psz_world_fx.h>

u32 KillTracker_GetTotal(KillTracker *tracker)
{
    KillBitSet *slot_set = tracker->slot_bits;

    if (slot_set) {
        KillBitSet *block_set = tracker->block_bits;

        if (block_set) {
            u32 slot_cnt = slot_set->bit_count;
            u32 block_cnt = block_set->bit_count;

            if (block_cnt >= slot_cnt)
                return block_cnt - slot_cnt;
        }
    }
    return 0;
}
