// FUN_020b41a0 - readable. matched: src/arm9/FUN_020b41a0.c
/* Remove a field drop entry by ID, despawn its actor, compact the drop table, and clear the trailing slot. */
#include <psz_ui_v7.h>

void DropPool_RemoveById(void *pool_ctx, s32 target_id)
{
    s32 idx;
    s32 match_idx;
    s32 pool_cnt = g_DropPoolMgrUnk.count;

    if (pool_cnt <= 0 || target_id < 0)
        return;
    match_idx = NPC_ACTION_NONE;
    for (idx = 0; idx < pool_cnt; ++idx) {
        if (g_DropPoolEntriesUnk[idx].drop_id == target_id) {
            match_idx = idx;
            break;
        }
    }
    if (match_idx < 0)
        return;
    if (g_DropPoolEntriesUnk[match_idx].actor_ptr) {
        DropActor_Despawn(g_DropPoolEntriesUnk[match_idx].actor_ptr);
        DropActor_Destroy(g_DropPoolEntriesUnk[match_idx].actor_ptr);
        g_DropPoolEntriesUnk[match_idx].actor_ptr = 0;
    }
    if (match_idx < DROP_POOL_CAPACITY - 1) {
        for (; match_idx < g_DropPoolMgrUnk.count - 1; ++match_idx) {
            g_DropPoolEntriesUnk[match_idx].actor_ptr = g_DropPoolEntriesUnk[match_idx + 1].actor_ptr;
            g_DropPoolEntriesUnk[match_idx].item_words = g_DropPoolEntriesUnk[match_idx + 1].item_words;
            g_DropPoolEntriesUnk[match_idx].position = g_DropPoolEntriesUnk[match_idx + 1].position;
            g_DropPoolEntriesUnk[match_idx].room_key = g_DropPoolEntriesUnk[match_idx + 1].room_key;
            g_DropPoolEntriesUnk[match_idx].drop_id = g_DropPoolEntriesUnk[match_idx + 1].drop_id;
            g_DropPoolEntriesUnk[match_idx].flag_a = g_DropPoolEntriesUnk[match_idx + 1].flag_a;
            g_DropPoolEntriesUnk[match_idx].flag_b = g_DropPoolEntriesUnk[match_idx + 1].flag_b;
            g_DropPoolEntriesUnk[match_idx].flag_c = g_DropPoolEntriesUnk[match_idx + 1].flag_c;
        }
    }
    --g_DropPoolMgrUnk.count;
    EquipItem_Init(&g_DropPoolEntriesUnk[g_DropPoolMgrUnk.count].item_words);
    {
        DropPoolEntryUnk *tail_entry = &g_DropPoolEntriesUnk[g_DropPoolMgrUnk.count];
        tail_entry->position = g_Vec3ZeroUnk;
        tail_entry->actor_ptr = 0;
        RoomKey_Reset(&tail_entry->room_key);
    }
}
