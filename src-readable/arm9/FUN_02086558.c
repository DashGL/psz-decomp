// FUN_02086558 - readable. matched: src/arm9/FUN_02086558.c
/* Return a pointer to the 8-byte party slot data record for index [0, 4), else null. */
#include <psz_gameplay_v2.h>

PartySlotData *PartyMgr_GetSlotData(s32 slot_idx)
{
    PartyMgrGlobal *party_mgr = g_PartyMgr;
    if (party_mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT)
        return &party_mgr->slot_data[slot_idx];
    return 0;
}
