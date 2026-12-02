// FUN_0203a580 - readable. matched: src/arm9/FUN_0203a580.c
/* Query the active status ailment type from the player actor's embedded status timer block. */
#include <psz_stage_ext.h>

s32 PlayerActor_GetAilmentType(PlayerActorExt *actor)
{
    return StageExt_StatusGetAilment(actor->status_timers);
}
