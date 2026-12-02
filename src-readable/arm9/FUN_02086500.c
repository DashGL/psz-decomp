// FUN_02086500 - readable. matched: src/arm9/FUN_02086500.c
/* Copy an 8-byte stat entry into the global PartyMgr for a valid slot index. */
#include <psz_gameplay_v3.h>

void PartyMgr_SetSlotStats(PartyStatEntry *stat_src, s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT)
        Gp3_PartyCopyStatEntry(&mgr->stats[slot_idx], stat_src);
}
