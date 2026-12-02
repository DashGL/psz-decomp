// FUN_02038d78 - readable. matched: src/arm9/FUN_02038d78.c
/* Tear down a player actor base object: release active effect, model, resource handles, and task base. */
#include <psz_stage_v4.h>

PlayerActorV4 *PlayerActorBase_DtorA(PlayerActorV4 *actor)
{
    STAGE_V4_ASSIGN_VTABLE(actor->vtable, g_PlayerBaseVtableAV4);
    STAGE_V4_ASSIGN_VTABLE(actor->sub_vtable, g_PlayerBaseVtableBV4);
    if (actor->active_fx) {
        ActorFx_ReleaseSlotV4(actor->active_fx);
        actor->active_fx = 0;
    }
    PlayerBase_ReleaseModelV4(actor);
    PlayerBase_ReleaseResHandlesV4(actor);
    TaskMgrBase_DtorV4(actor);
    return actor;
}
