// FUN_02036af0 - readable. matched: src/arm9/FUN_02036af0.c
/* Resume a stage actor, unlock its subsystems, and set its resume-dirty flag bit. */
#include <psz_stage_v2.h>

void StageActor_Resume(StageActorV2 *actor)
{
    StageActor_ClearHideBit(actor, 0);
    StageActor_ResumeMove(actor);
    StageActor_ResumeCol(actor);
    StageActor_ResumeStatus(actor);
    StageActor_UnlockFxBit(actor, 0);
    actor->state_flags |= STAGE_ACTOR_RESUME_DIRTY_BIT;
}
