// FUN_020865d0 - readable. matched: src/arm9/FUN_020865d0.c
/* Copy a 12-byte party member sync record out of the global PartyMgr for a valid slot index. */
#include <psz_gameplay_v3.h>

void PartyMgr_GetSlotSyncRec(PartyMemberSyncRec *rec_dst, s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && rec_dst && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT)
        PartyMemberSyncRec_Copy(rec_dst, &mgr->sync_recs[slot_idx]);
}
