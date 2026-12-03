// FUN_02085914 - readable. matched: src/arm9/FUN_02085914.c
/* Initialize the 4-slot party manager vtable, member sub-nodes, sync flag buffer, and global party state. */
#include "psz_game_v8.h"

G8PartyMgr *PartyMgr_Init(G8PartyMgr *mgr)
{
    mgr->vtable = &g_G8PartyMgrVtable;
    G8PartyMemberSlot *slot = mgr->slots;
    G8PartyMemberSlot *slot_end = &mgr->slots[G8_PARTY_SLOT_COUNT];
    do {
        G8ListNode_Init(slot->node_a);
        G8ListNode_Init(slot->node_b_head);
        G8SubTrack_Init(&slot->sync_flag);
        slot++;
    } while (slot < slot_end);
    mgr->active_index = -1;
    mgr->active_count = 0;
    mgr->state_25c = 0;
    mgr->state_25e = 0;
    crt_clear(mgr->sync_flags, sizeof(mgr->sync_flags));
    G8PartyMgr_ResetGlobal();
    G8PartyMgr_Refresh(mgr);
    return mgr;
}
