// FUN_02036f40 - readable. matched: src/arm9/FUN_02036f40.c
/* Synchronize a stage actor's ground-based effect lock bit from ground collision below it. */
#include <psz_stage_v2.h>

void StageActor_SyncGroundFxLock(StageActorV2 *actor)
{
    if (StageActor_IsGroundedMode(actor) == 1 && g_StageGroundActive) {
        if (!StageGround_QueryAtPos(&actor->pos, STAGE_ACTOR_GROUND_MASK))
            StageActor_LockFxBit(actor, STAGE_ACTOR_GROUND_LOCK_BIT);
        else
            StageActor_UnlockFxBit(actor, STAGE_ACTOR_GROUND_LOCK_BIT);
    }
}
