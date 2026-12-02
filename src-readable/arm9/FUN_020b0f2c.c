// FUN_020b0f2c - readable. matched: src/arm9/FUN_020b0f2c.c
/* Dispatch a positioned tech effect with its high flag bit enabled for the stage model actor. */
#include <psz_ui_v3.h>

void *StageModelActor_SpawnFlaggedFx(StageModelActor *actor, s32 effect_id, const VecFx32 *pos)
{
    TechEffectRequest req;
    VecFx32 fx_pos;

    TechRequest_Reset(&req);
    req.effect_id = effect_id;
    req.owner_id = actor->fx_owner_id;
    vec3_copy(&fx_pos, pos);
    req.position = fx_pos;
    req.flags |= STAGE_MODEL_FX_FLAG_BIT;
    return TechEffect_Dispatch(&req, 0, 0);
}
