// FUN_0203bf9c - readable. matched: src/arm9/FUN_0203bf9c.c
/* Return 1 when the player actor's current PP is greater than or equal to max PP. */
#include <psz_stage_ext.h>

s32 PlayerActor_IsPpFull(PlayerActorExt *actor)
{
    return actor->curr_pp >= actor->max_pp;
}
