// FUN_02038db8 - readable. matched: src/arm9/FUN_02038db8.c
/* Tear down a player actor base object and release its memory via the secondary heap allocator. */
#include <psz_stage_v4.h>

PlayerActorV4 *PlayerActorBase_Delete(PlayerActorV4 *actor)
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
    psz_free_secondary_v4(actor);
    return actor;
}
