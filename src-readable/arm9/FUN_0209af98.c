// FUN_0209af98 - readable. matched: src/arm9/FUN_0209af98.c
/* Search the global loot manager's pending drop queue by identifier and materialize the matching item. */
#include <psz_ui_v5.h>

s32 LootDropMgr_FindPendingDrop(s32 drop_id, void *out_item)
{
    if (LootDropMgr_IsReady()) {
        LootDropMgr *mgr = g_LootDropMgr;
        LootPendingEntry *entry = mgr->pending_drops;
        LootPendingEntry *end_entry = entry + mgr->pending_count;

        for (; entry < end_entry; entry++) {
            if (entry->drop_id == UI_TO_S16(drop_id)) {
                LootDrop_MaterializeItem(&entry->raw_item, out_item, 0);
                return 1;
            }
        }
    }
    return 0;
}
