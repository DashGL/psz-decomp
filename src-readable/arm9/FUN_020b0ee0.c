// FUN_020b0ee0 - readable. matched: src/arm9/FUN_020b0ee0.c
/* Dispatch a uniformly scaled tech effect at the given world position owned by the stage actor. */
#include <psz_ui_v3.h>

void *StageModelActor_SpawnScaledFx(StageModelActor *actor, s32 effect_id, const VecFx32 *pos, fx32 uniform_scale)
{
    TechEffectRequest req;
    VecFx32 fx_pos;
    VecFx32 fx_scale;

    TechRequest_Reset(&req);
    req.effect_id = effect_id;
    req.owner_id = actor->fx_owner_id;
    vec3_copy(&fx_pos, pos);
    req.position = fx_pos;
    fx_scale.x = uniform_scale;
    fx_scale.y = uniform_scale;
    fx_scale.z = uniform_scale;
    req.scale = fx_scale;
    return TechEffect_Dispatch(&req, 0, 0);
}
