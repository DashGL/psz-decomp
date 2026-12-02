// FUN_020720f0 - readable. matched: src/arm9/FUN_020720f0.c
/* Quantize the follow camera's current yaw angle to the nearest 90-degree cardinal quadrant. */
#include <psz_action_ui.h>

u32 FollowCamera_QuantizeCardinalYaw(FollowCamera *cam)
{
    u32 yaw = cam->curr_yaw;

    if (yaw <= QUADRANT_BOUND_NE || yaw > QUADRANT_BOUND_NW)
        return 0;
    if (yaw <= QUADRANT_BOUND_SE)
        return QUADRANT_EAST_ANGLE;
    if (yaw <= QUADRANT_BOUND_SW)
        return QUADRANT_SOUTH_ANGLE;
    return QUADRANT_WEST_ANGLE;
}
