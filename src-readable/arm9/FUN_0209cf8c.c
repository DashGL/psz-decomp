// FUN_0209cf8c - readable. matched: src/arm9/FUN_0209cf8c.c
/* Clear all recorded kill bits in both optional KillTracker BitSets. */
#include <psz_world_fx.h>

void KillTracker_Reset(KillTracker *tracker)
{
    if (tracker->slot_bits)
        BitSet_ClearAll(tracker->slot_bits);
    if (tracker->block_bits)
        BitSet_ClearAll(tracker->block_bits);
}
