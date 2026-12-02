// FUN_02086cb8 - readable. matched: src/arm9/FUN_02086cb8.c
/* Count living field enemy actors whose squared distance from origin_pos is below max_dist_sq. */
#include <psz_gameplay_v5.h>

s32 FieldActor_CountEnemiesWithinDist(VecFx32 *origin_pos, s32 *max_dist_sq)
{
    void *list_mgr = g_FieldEnemyListMgr;
    s32 enemy_total = FieldEnemyList_GetCount(list_mgr);
    s32 actor_id = FieldEnemyList_GetStartId(list_mgr, 0);
    s32 hit_count, step_idx, cur_dist;
    VecFx32 enemy_pos, delta_vec;

    if (actor_id == -1)
        return 0;
    hit_count = 0;
    for (step_idx = 0; step_idx < enemy_total; step_idx++, actor_id++) {
        FieldEnemyActor *enemy = FieldActorEntry_AsEnemy(FieldActorTable_GetEntry(g_FieldActorTable, actor_id));

        if (enemy && enemy->stats && !GP5_ENUM_BOOL(enemy->stats->status_flags & 2)) {
            enemy_pos = enemy->pos;
            Vec3_Sub(&delta_vec, &enemy_pos, origin_pos);
            Vec3_LengthSq(&cur_dist, &delta_vec);
            if (GP5_ENUM_BOOL(*max_dist_sq > cur_dist))
                hit_count++;
        }
    }
    return hit_count;
}
