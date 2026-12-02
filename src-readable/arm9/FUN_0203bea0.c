// FUN_0203bea0 - readable. matched: src/arm9/FUN_0203bea0.c
/* Return 1 when the player actor's target-lock byte at +0x1fc is non-zero. */
#include <psz_stage_ext.h>

s32 PlayerActor_HasTargetLock(PlayerActorExt *actor)
{
    return actor->has_target_lock != 0;
}
