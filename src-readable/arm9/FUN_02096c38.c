// FUN_02096c38 - readable. matched: src/arm9/FUN_02096c38.c
/* Collect all pending NPC party member IDs, process each pending slot, and clear the pending mask. */
#include <psz_ui_v4.h>

void NpcPartyMgr_FlushPending(NpcPartyMgr *mgr)
{
    s32 pending_ids[NPC_PARTY_SLOT_COUNT];
    s32 pending_count = NpcPartyMgr_CollectPendingIds(mgr, pending_ids);
    s32 item_idx;

    for (item_idx = 0; item_idx < pending_count; item_idx++)
        NpcPartyMgr_ProcessPendingSlot(mgr, pending_ids[item_idx]);
    mgr->pending_mask = 0;
}
