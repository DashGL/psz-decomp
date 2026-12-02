// FUN_0203c17c - readable. matched: src/arm9/FUN_0203c17c.c
/* Reset the player actor's technique-cast fields to idle with 1.0 fixed-point scale. */
#include <psz_stage_ext.h>

void PlayerActor_ResetCastState(PlayerActorExt *actor)
{
    actor->cast_active = 0;
    actor->cast_step = 1;
    actor->cast_scale = FX32_ONE;
    actor->cast_timer = 0;
}
