// FUN_0208652c - readable. matched: src/arm9/FUN_0208652c.c
/* Copy an 8-byte stat entry out of the global PartyMgr for a valid slot index and destination. */
#include <psz_gameplay_v3.h>

void PartyMgr_GetSlotStats(PartyStatEntry *stat_dst, s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && stat_dst && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT)
        Gp3_PartyCopyStatEntry(stat_dst, &mgr->stats[slot_idx]);
}
