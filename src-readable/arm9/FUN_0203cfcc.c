// FUN_0203cfcc - readable. matched: src/arm9/FUN_0203cfcc.c
/* Set the player actor's yaw angle halfword at +0x82. */
#include <psz_stage_ext.h>

void PlayerActor_SetYawAngle(PlayerAngleView *angle_view, u32 yaw_val)
{
    angle_view->yaw_angle = yaw_val;
}
