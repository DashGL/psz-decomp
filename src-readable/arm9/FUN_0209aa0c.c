// FUN_0209aa0c - readable. matched: src/arm9/FUN_0209aa0c.c
/* Rebuild the stage spawn entry table across both spawn groups from current zone data and populate valid records. */
#include "psz_game_v10.h"

#ifdef __cplusplus
extern "C" {
#endif

void StageSpawn_BuildEntryTable(G10StageSpawnMgr *mgr)
{
    G10SpawnQueryEntry entries[G10_SPAWN_LIST_GROUPS][G10_SPAWN_LIST_MAX_ENTRIES];
    int counts[G10_SPAWN_LIST_GROUPS];
    int group_sum = 0;

    for (int grp = 0; grp < G10_SPAWN_LIST_GROUPS; ++grp) {
        counts[grp] = G10_SpawnListQuery(G10_TargetListMgr, G10_AS_S8(G10_StageZoneInfoPtr[22]), grp, entries[grp]);
        group_sum += counts[grp];
        mgr->group_counts[grp] = 0;
    }
    if (mgr->records) {
        G10_HeapFreeBlock(mgr->records);
        mgr->records = 0;
    }
    if (group_sum <= 0)
        return;
    int total_slots = 0;
    for (int grp = 0; grp < G10_SPAWN_LIST_GROUPS; ++grp) {
        for (int idx = 0; idx < counts[grp]; ++idx)
            total_slots += G10_AS_U8(mgr->spawn_data[entries[grp][idx].offset + 12]);
    }
    mgr->records = G10_AS_CHAR_PTR(G10_HeapAllocArray(total_slots, G10_SPAWN_RECORD_STRIDE, 0, G10_FN_PTR(G10_SpawnRecordDtor), 0));
    if (!mgr->records)
        return;
    int used = 0;
    int spawn_type, entry_count, sub_idx;
    for (int grp = 0; grp < G10_SPAWN_LIST_GROUPS; ++grp) {
        G10SpawnQueryEntry *group_entries = entries[grp];
        int group_len = counts[grp];
        for (int idx = 0; idx < group_len; ++idx) {
            int data_off = group_entries[idx].offset;
            spawn_type = group_entries[idx].spawn_type;
            entry_count = G10_AS_U8(mgr->spawn_data[data_off + 12]);
            for (sub_idx = 0; sub_idx < entry_count; ++sub_idx) {
                if (used < total_slots) {
                    if (G10_SpawnRecordInit(mgr, G10_SpawnGetEntryPtr(mgr->spawn_data, data_off, sub_idx), spawn_type, mgr->records + G10_SPAWN_RECORD_STRIDE * used + 2)) {
                        mgr->records[G10_SPAWN_RECORD_STRIDE * used] = G10_AS_S8(spawn_type);
                        ++used;
                        ++mgr->group_counts[grp];
                    }
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
