// FUN_0203bf84 - readable. matched: src/arm9/FUN_0203bf84.c
/* Return 1 when the player actor's current HP is greater than or equal to max HP. */
#include <psz_stage_ext.h>

s32 PlayerActor_IsHpFull(PlayerActorExt *actor)
{
    return actor->curr_hp >= actor->max_hp;
}
