// FUN_0203c170 - readable. matched: src/arm9/FUN_0203c170.c
/* Mark the player actor's technique-cast state word at +0x208 as active. */
#include <psz_stage_ext.h>

void PlayerActor_SetCastActive(PlayerActorExt *actor)
{
    actor->cast_active = 1;
}
