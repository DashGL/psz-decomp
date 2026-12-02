// FUN_0203e038 - readable. matched: src/arm9/FUN_0203e038.c
/* Release the player's shadow effect when no model is loaded, or spawn effect 54 when a model appears. */
#include <psz_stage_v4.h>

void PlayerActor_SyncShadowFx(PlayerActorV4 *actor)
{
    void *model = actor->model_obj;
    if (!model && actor->shadow_fx) {
        ActorFx_ReleaseSlotV4(actor->shadow_fx);
        actor->shadow_fx = 0;
    } else if (model && !actor->shadow_fx) {
        TechSpawnReqV4 req;
        TechSpawnReq_ResetDefaults(&req);
        req.owner_id = actor->actor_id;
        req.effect_id = STAGE_FX_EFFECT_SHADOW;
        actor->shadow_fx = TechSpawnObj_CreateFromSrcV4(&req);
        if (actor->shadow_fx)
            TechSpawnObj_SetVisibleV4(actor->shadow_fx, 0);
    }
}
