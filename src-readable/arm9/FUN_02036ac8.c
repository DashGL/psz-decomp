// FUN_02036ac8 - readable. matched: src/arm9/FUN_02036ac8.c
/* Suspend a stage actor by hiding models, pausing move/collision/status, and locking fx. */
#include <psz_stage_v2.h>

void StageActor_Suspend(StageActorV2 *actor)
{
    StageActor_SetHideBit(actor, 0);
    StageActor_SuspendMove(actor);
    StageActor_SuspendCol(actor);
    StageActor_SuspendStatus(actor);
    StageActor_LockFxBit(actor, 0);
}
