// FUN_02035490 - readable. matched: src/arm9/FUN_02035490.c
/* Tear down a stage actor's effect node, controller, registry entry, and components, then free it. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

StageActorDtorCppV5 *StageActor_DeleteV5(StageActorDtorCppV5 *actor)
{
    STAGE_V5_ASSIGN_VTABLE(actor->vtable, g_StageActorVtableV5);
    if (actor->fx_node) {
        EffectNode_SetParamsV5(actor->fx_node, 0, 0, 0);
        EffectNode_ReleaseV5(actor->fx_node);
        actor->fx_node = 0;
    }
    STAGE_V5_CPP_DELETE_CTRL(actor, state_ctrl);
    StageActorRegistry_UnregisterV5(g_StageActorRegistryV5, actor->actor_id);
    actor->actor_id = STAGE_V5_SENTINEL_NONE;
    StageActor_CleanMoveV5(actor);
    StageActor_CleanEventsV5(actor);
    StageActor_CleanCombatV5(actor);
    StageActor_CleanAnimV5(actor);
    StageActor_CleanCollidersV5(actor);
    StageActor_CleanPartsV5(actor);
    psz_delete(actor);
    return actor;
}

#ifdef __cplusplus
}
#endif
