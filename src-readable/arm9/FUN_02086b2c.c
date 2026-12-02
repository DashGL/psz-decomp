// FUN_02086b2c - readable. matched: src/arm9/FUN_02086b2c.c
/* Find the nearest living field enemy actor ID to origin_pos, skipping excluded_id. */
#include <psz_gameplay_v5.h>

s32 FieldActor_FindNearestEnemy(s32 excluded_id, VecFx32 *origin_pos)
{
    void *list_mgr = g_FieldEnemyListMgr;
    s32 actor_id = FieldEnemyList_GetStartId(list_mgr, 0);
    s32 enemy_total = FieldEnemyList_GetCount(list_mgr);
    s32 best_id, best_dist, step_idx, cur_dist;
    VecFx32 enemy_pos, delta_vec;

    if (actor_id == -1)
        return -1;
    best_id = -1;
    best_dist = ENEMY_DIST_INF;
    for (step_idx = 0; step_idx < enemy_total; step_idx++, actor_id++) {
        if (actor_id != excluded_id) {
            FieldEnemyActor *enemy = FieldActorEntry_AsEnemy(FieldActorTable_GetEntry(g_FieldActorTable, actor_id));

            if (enemy && enemy->stats && !GP5_ENUM_BOOL(enemy->stats->status_flags & 2)) {
                enemy_pos = enemy->pos;
                Vec3_Sub(&delta_vec, &enemy_pos, origin_pos);
                Vec3_LengthSq(&cur_dist, &delta_vec);
                if (GP5_ENUM_BOOL(best_dist > cur_dist)) {
                    best_dist = GP5_VOL_LOAD_S32(cur_dist);
                    best_id = actor_id;
                }
            }
        }
    }
    return best_id;
}
