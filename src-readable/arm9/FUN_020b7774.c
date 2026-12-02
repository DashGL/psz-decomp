// FUN_020b7774 - readable. matched: src/arm9/FUN_020b7774.c
/* Reset the party record manager header and clear all 20 party record entries. */
#include <psz_engine_v2.h>

void PartyRecMgr_ClearAll(PartyRecMgr *mgr)
{
    s32 entry_idx;

    mgr->active_flag = 0;
    mgr->active_idx = PARTY_MEMBER_EMPTY;
    for (entry_idx = 0; entry_idx < PARTY_REC_ENTRY_COUNT; entry_idx++)
        PartyRec_ClearEntry(&mgr->entries[entry_idx]);
}
