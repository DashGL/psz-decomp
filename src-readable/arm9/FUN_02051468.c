// FUN_02051468 - readable. matched: src/arm9/FUN_02051468.c
/* Record an available spawn entry's local group offset and mark its enemy spawn group active. */
#include <psz_gameplay_v3.h>

void EnemyPoolMgr_MarkWaveMember(EnemyPoolMgr *pool, EnemySpawnQueryArg *query)
{
    s32 idx = query->spawn_index;
    if (idx >= 0 && idx < *pool->spawn_count_ptr) {
        EnemySpawnEntry *entry = &pool->spawns[idx];
        if (Gp3_EnemySpawnIsAvailable(entry)) {
            EnemySpawnGroup *group = &pool->groups[entry->group_idx];
            group->local_offset = idx - group->base_spawn_index;
            group->flags |= ENEMY_GROUP_FLAG_ACTIVE;
        }
    }
}
