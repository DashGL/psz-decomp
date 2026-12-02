// FUN_020513ec - readable. matched: src/arm9/FUN_020513ec.c
/* Read the active enemy spawn kind into out_kind when spawning is active, returning 1 on success. */
#include <psz_gameplay_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

int EnemyPoolMgr_GetActiveSpawnKind(EnemyPoolMgr *pool_mgr, s32 *out_kind)
{
    int is_running;
    *out_kind = 0;
    is_running = GP2_BOOL(pool_mgr->spawn_active != 0);
    if (is_running) {
        s32 group_base = pool_mgr->groups[pool_mgr->area_code].base_spawn_idx;
        EnemySpawnEntry *spawn_tbl = pool_mgr->spawns;
        s32 spawn_idx = group_base + pool_mgr->pending_group;
        *out_kind = spawn_tbl[spawn_idx].spawn_kind;
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
