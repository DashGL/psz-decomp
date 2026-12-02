// FUN_0209cfa8 - readable. matched: src/arm9/FUN_0209cfa8.c
/* Mark a validated (category, slot, bit) entry in the 160-bit category-slot BitSet. */
#include <psz_world_fx.h>

void KillTracker_MarkCategorySlot(KillTracker *tracker, s32 cat_idx, s32 slot_idx, s32 bit_idx)
{
    KillBitSet *bit_set = tracker->slot_bits;

    if (bit_set && cat_idx >= 0 && cat_idx < KILL_TRACKER_CATEGORY_COUNT
        && slot_idx >= 0 && slot_idx < KILL_TRACKER_SLOTS_PER_CAT
        && bit_idx >= 0 && bit_idx < KILL_TRACKER_BITS_PER_SLOT)
        BitSet_SetBit(bit_set,
                      KILL_TRACKER_CAT_BIT_STRIDE * cat_idx
                          + KILL_TRACKER_BITS_PER_SLOT * slot_idx + bit_idx);
}
