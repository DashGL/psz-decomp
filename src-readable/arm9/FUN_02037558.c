// FUN_02037558 - readable. matched: src/arm9/FUN_02037558.c
/* Set state flag bit 3 on the stage actor. */
#include <psz_stage_col.h>

void StageActor_SetStateFlagBit3(StageActor *actor)
{
    actor->state_flags |= STAGE_ACTOR_FLAG_BIT3;
}
