// FUN_020b3f50 - readable. matched: src/arm9/FUN_020b3f50.c
/* Add a field drop item to the 50-slot global drop pool, evicting an older entry first when full. */
#include <psz_ui_v7.h>

s32 DropPool_AddItem(void *pool_ctx, void *item_src, VecFx32 *drop_pos, void *room_key_src, s32 drop_flag, s32 req_id)
{
    s32 scan_idx;
    s32 drop_id;
    BagItemKey4 key_copy;

    while (g_DropPoolMgr.count >= DROP_POOL_CAPACITY) {
        drop_id = g_DropPoolOldestSlot[4];
        for (scan_idx = 0; scan_idx < DROP_POOL_EVICT_SCAN_MAX; scan_idx++) {
            key_copy = g_DropPoolEntries[scan_idx].item_key;
            if (DropItem_IsLowPriority(&key_copy, 4)) {
                drop_id = g_DropPoolEntries[scan_idx].drop_id;
                break;
            }
        }
        DropPool_RemoveById(pool_ctx, drop_id);
    }
    if (req_id == NPC_ACTION_NONE)
        drop_id = g_DropPoolMgr.next_id;
    else
        drop_id = UIV7_TO_U8(req_id);
    {
        void *spawned_actor = DropActor_Spawn(item_src, drop_pos, drop_id);

        g_DropPoolEntries[g_DropPoolMgr.count].drop_id = drop_id;
        BagItem_Copy(&g_DropPoolEntries[g_DropPoolMgr.count].item_key, item_src);
        {
            DropPoolEntry *slot_entry = &g_DropPoolEntries[g_DropPoolMgr.count];
            slot_entry->position = *drop_pos;
            RoomKey_Copy(slot_entry->room_key, room_key_src);
        }
        g_DropPoolEntries[g_DropPoolMgr.count].drop_flag = drop_flag;
        g_DropPoolEntries[g_DropPoolMgr.count].actor_ptr = spawned_actor;
        g_DropPoolMgr.count++;
        g_DropPoolMgr.next_id++;
    }
    return drop_id;
}
