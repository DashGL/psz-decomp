// FUN_0203528c - readable. matched: src/arm9/FUN_0203528c.c
/* Clear the party actor manager slot entry when slot_idx passes bounds validation. */
#include <psz_stage_col.h>

void PartyActorMgr_ClearSlot(void **slot_table, s32 slot_idx)
{
    if (PartyActorMgr_IsValidSlot(slot_idx))
        slot_table[slot_idx] = 0;
}
