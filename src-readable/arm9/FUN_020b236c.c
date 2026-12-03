// FUN_020b236c - readable. matched: src/arm9/FUN_020b236c.c
/* Copy an 8-byte record from the 2-entry table embedded at +0x58 when slot_idx is below 2. */
#include "psz_game_v8.h"

void PairSlotTable_CopyEntry(void *owner, int slot_idx, void *dst)
{
    if (slot_idx < G8_PAIR_SLOT_LIMIT)
        G8PairSlot_Copy8(G8_PAIR_SLOT_ENTRY(owner, slot_idx), dst);
}
