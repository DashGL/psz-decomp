// FUN_0208657c - readable. matched: src/arm9/FUN_0208657c.c
/* Store a party member sync record into the global PartyMgr and mark that slot dirty. */
#include <psz_gameplay_v3.h>

void PartyMgr_SetSlotSyncRec(PartyMemberSyncRec *rec_src, s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        PartyMemberSyncRec_Copy(&mgr->sync_recs[slot_idx], rec_src);
        mgr = g_PartyMgr;
        mgr->sync_dirty[slot_idx] = 1;
    }
}
