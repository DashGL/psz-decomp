// FUN_02084368 - readable. matched: src/arm9/FUN_02084368.c
/* Return the AreaCamera's current unsigned 16-bit yaw angle. */
#include <psz_save.h>

u32 AreaCamera_GetYaw(AreaCamera *cam)
{
    return cam->yaw;
}
