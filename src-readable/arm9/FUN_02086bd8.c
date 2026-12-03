// FUN_02086bd8 - readable. matched: src/arm9/FUN_02086bd8.c
/* Find the closest active party member or non-alerted enemy actor to ref_pos, skipping excluded_id. */
#include "psz_game_v8.h"

int FieldActor_FindNearestOther(int excluded_id, VecFx32 *ref_pos)
{
    int closest_id = -1;
    s32 min_dist, idx, start_id, enemy_count, cand_id, dist_a, dist_b;
    G8TargetActorPos *party_actor;
    G8EnemyActorPos *enemy_actor;
    void *spawn_mgr;
    VecFx32 member_pos, delta_a, delta_b;
    for (idx = 0; idx <= 3; idx++) {
        if (idx == excluded_id)
            continue;
        party_actor = G8Party_GetSlotActor(idx);
        if (!party_actor)
            continue;
        vec3_copy(&member_pos, &party_actor->pos);
        G8Vec3_Sub(&delta_a, &member_pos, ref_pos);
        G8Vec3_Length(&dist_a, &delta_a);
        if (closest_id == -1 || G8_ENUM_BOOL(min_dist > dist_a)) {
            min_dist = dist_a;
            closest_id = idx;
        }
    }
    spawn_mgr = g_G8EnemySpawnMgr;
    start_id = G8EnemyMgr_GetStartId(spawn_mgr, 0);
    enemy_count = G8EnemyMgr_GetCount(spawn_mgr);
    for (idx = 0; idx < enemy_count; idx++) {
        cand_id = start_id + idx;
        if (cand_id == excluded_id)
            continue;
        enemy_actor = G8Roster_GetEnemyObj(G8Roster_GetActorId(g_G8ActorRoster, cand_id));
        if (!enemy_actor)
            continue;
        if (G8StageBoss_IsAlerted(enemy_actor))
            continue;
        G8Vec3_Sub(&delta_b, &enemy_actor->pos, ref_pos);
        G8Vec3_Length(&dist_b, &delta_b);
        if (closest_id == -1 || G8_ENUM_BOOL(min_dist > dist_b)) {
            closest_id = cand_id;
            min_dist = dist_b;
        }
    }
    return closest_id;
}
