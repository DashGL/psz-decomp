// FUN_0209cf20 - readable. matched: src/arm9/FUN_0209cf20.c
/* Construct a KillTracker with a 160-bit category-slot BitSet and 40-bit block BitSet. */
#include <psz_world_fx.h>

KillTracker *KillTracker_Ctor(KillTracker *tracker)
{
    KillBitSet *bit_set;

    tracker->slot_bits = 0;
    tracker->block_bits = 0;
    bit_set = psz_new(sizeof(KillBitSet));
    if (bit_set)
        bit_set = BitSet_Init(bit_set, KILL_TRACKER_SLOT_BIT_COUNT);
    tracker->slot_bits = bit_set;
    bit_set = psz_new(sizeof(KillBitSet));
    if (bit_set)
        bit_set = BitSet_Init(bit_set, KILL_TRACKER_BLOCK_BIT_COUNT);
    tracker->block_bits = bit_set;
    return tracker;
}
