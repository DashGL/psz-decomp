// FUN_0203d440 - readable. matched: src/arm9/FUN_0203d440.c
/* Return the player actor's unsigned yaw angle halfword at +0x82. */
#include <psz_stage_ext.h>

u32 PlayerActor_GetYawAngle(PlayerAngleView *angle_view)
{
    return angle_view->yaw_angle;
}
