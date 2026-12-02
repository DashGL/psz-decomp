// FUN_02085188 - readable. matched: src/arm9/FUN_02085188.c
/* Look up a party slot data record by index and store the supplied 16-bit parameter if valid. */
#include <psz_gameplay_v2.h>

void PartyMgr_SetSlotParam(s32 slot_idx, u32 param_val)
{
    PartySlotData *slot_rec = PartyMgr_GetSlotData(slot_idx);
    if (slot_rec)
        slot_rec->value = param_val;
}
