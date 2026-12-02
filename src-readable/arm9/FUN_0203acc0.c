// FUN_0203acc0 - readable. matched: src/arm9/FUN_0203acc0.c
/* Place a player actor at its stage spawn point and sync previous, root, and fallback positions. */
#include <psz_stage_v5.h>

void PlayerActor_ApplySpawnTransformV5(PlayerActorV5 *actor)
{
    VecFx32 spawn_pos = PLAYER_V5_LOAD_ZERO_VEC();
    u16 spawn_yaw = 0;
    void *spawn_mgr = g_StageSpawnMgrV5;

    if (spawn_mgr)
        StageSpawnMgr_GetActorSpawnV5(spawn_mgr, &spawn_pos, &spawn_yaw, actor->net_actor_id);
    PlayerActor_SetPosV5(actor, &spawn_pos);
    VecFx32_CopyRawV5(&actor->prev_pos, VecFx32_CopyRawV5(&actor->root_pos, &actor->pos));
    PlayerActor_SetYawV5(actor, spawn_yaw);
    actor->spawn_yaw = spawn_yaw;

    spawn_mgr = g_StageSpawnMgrV5;
    if (spawn_mgr) {
        StageSpawnMgr_GetFallbackSpawnV5(spawn_mgr, &spawn_pos, &spawn_yaw);
        actor->spawn_pos.x = spawn_pos.x;
        actor->spawn_pos.y = spawn_pos.y;
        actor->spawn_pos.z = spawn_pos.z;
    } else
        VecFx32_CopyRawV5(&actor->spawn_pos, &actor->pos);
}
