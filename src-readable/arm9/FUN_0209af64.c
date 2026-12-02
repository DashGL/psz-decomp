// FUN_0209af64 - readable. matched: src/arm9/FUN_0209af64.c
/* Append a pending drop identifier and tag to the global loot manager's bounded queue. */
#include <psz_ui_v5.h>

void LootDropMgr_EnqueuePendingDrop(u32 drop_id, u32 drop_tag)
{
    LootDropMgr *mgr = g_LootDropMgr;

    if (mgr) {
        s32 cur_count = mgr->pending_count;
        if (cur_count < LOOT_MGR_PENDING_CAP) {
            LootPendingEntry *entry = &mgr->pending_drops[cur_count];
            entry->drop_id = drop_id;
            entry->tag = drop_tag;
            mgr->pending_count++;
        }
    }
}
