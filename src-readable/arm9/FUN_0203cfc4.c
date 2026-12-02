// FUN_0203cfc4 - readable. matched: src/arm9/FUN_0203cfc4.c
/* Set the player actor's pitch angle halfword at +0x86. */
#include <psz_stage_ext.h>

void PlayerActor_SetPitchAngle(PlayerAngleView *angle_view, u32 pitch_val)
{
    angle_view->pitch_angle = pitch_val;
}
