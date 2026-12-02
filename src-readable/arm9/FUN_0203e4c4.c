// FUN_0203e4c4 - readable. matched: src/arm9/FUN_0203e4c4.c
/* Advance player motion update and increment the wrapping 0..30 tick counter. */
#include <psz_stage_ext.h>

void PlayerActor_StepTickCounter(PlayerActorExt *actor)
{
    StageExt_PlayerUpdateMotion(actor);
    actor->tick_count++;
    if (actor->tick_count > PLAYER_TICK_WRAP_LIMIT)
        actor->tick_count = 0;
}
