// FUN_0203b8a0 - readable. matched: src/arm9/FUN_0203b8a0.c
/* Dispatch a tech effect owned by a player actor at the specified world position. */
#include <psz_stage_v4.h>

s32 PlayerActor_SpawnEffectAtPos(PlayerActorV4 *actor, u32 effect_id, const VecFx32 *world_pos, s32 high_prio)
{
    TechSpawnReqV4 req;
    VecFx32 spawn_pos;
    TechSpawnReq_ResetDefaults(&req);
    req.effect_id = effect_id;
    req.owner_id = actor->actor_id;
    vec3_copy(&spawn_pos, world_pos);
    req.pos = spawn_pos;
    if (high_prio == 1)
        req.flags |= STAGE_FX_FLAG_HIGH_PRIO;
    return TechEffect_DispatchV4(&req, 0, 0);
}
