// FUN_02037568 - readable. matched: src/arm9/FUN_02037568.c
/* Clear state flag bit 3 on the stage actor. */
#include <psz_stage_col.h>

void StageActor_ClearStateFlagBit3(StageActor *actor)
{
    actor->state_flags &= ~STAGE_ACTOR_FLAG_BIT3;
}
