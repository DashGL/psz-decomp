// FUN_020352a4 - readable. matched: src/arm9/FUN_020352a4.c
/* Return the party actor slot entry at slot_idx if valid, else null. */
#include <psz_stage_col.h>

void *PartyActorMgr_GetSlot(void **slot_table, u32 slot_idx)
{
    if (PartyActorMgr_IsValidSlot(slot_idx))
        return slot_table[slot_idx];
    return 0;
}
