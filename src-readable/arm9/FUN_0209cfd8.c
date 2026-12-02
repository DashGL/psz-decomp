// FUN_0209cfd8 - readable. matched: src/arm9/FUN_0209cfd8.c
/* Mark a validated (block, bit) entry in the 40-bit block BitSet. */
#include <psz_world_fx.h>

void KillTracker_MarkBlockBit(KillTracker *tracker, s32 block_idx, s32 bit_idx)
{
    KillBitSet *bit_set = tracker->block_bits;

    if (bit_set && block_idx >= 0 && block_idx < KILL_TRACKER_CATEGORY_COUNT
        && bit_idx >= 0 && bit_idx < KILL_TRACKER_BITS_PER_SLOT)
        BitSet_SetBit(bit_set, KILL_TRACKER_BITS_PER_SLOT * block_idx + bit_idx);
}
