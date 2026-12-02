// FUN_020b56b4 - readable. matched: src/arm9/FUN_020b56b4.c
/* Spawn a timed actor effect at the computed position and configure scale, animation, and owner parameter. */
#include <psz_engine_v2.h>

void ActorFx_SpawnTimedEffect(void *ctx, void *owner, const EffectSpawnDesc *desc, s32 owner_param)
{
    VecFx32 spawn_pos;
    ActorFxWork *fx_work;

    ActorFx_ComputePos(owner, &spawn_pos, desc, 0);
    fx_work = ActorFx_Spawn(desc->effect_id, &spawn_pos, 0, owner,
                            ActorFx_ResolveParam(owner, desc), ACTOR_FX_PRIORITY_DEFAULT, 0, 0);
    if (fx_work)
        ENG2_INIT_TIMED_FX(fx_work, owner_param);
}
