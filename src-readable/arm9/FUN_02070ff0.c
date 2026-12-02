// FUN_02070ff0 - readable. matched: src/arm9/FUN_02070ff0.c
/* Update follow-camera target coordinates and smooth radial distance toward max_dist. */
#include <psz_action_ui.h>

void FollowCamera_UpdateTargetPos(FollowCamera *cam, fx32 target_x, fx32 target_y, fx32 target_z)
{
    Vec2Fx32 step_delta;
    Vec2Fx32 origin_delta;

    Vec2Fx32_Set(&step_delta, target_x - cam->target_pos.x, target_z - cam->target_pos.z);
    Vec2Fx32_Set(&origin_delta, target_x - cam->origin_pos.x, target_z - cam->origin_pos.z);
    cam->transition.step_dist = Vec2Fx32_Mag(&step_delta);
    cam->target_pos.x = target_x;
    cam->target_pos.y = target_y;
    cam->target_pos.z = target_z;
    fx32 radial_dist = Vec2Fx32_Mag(&origin_delta);
    fx32 max_radius = cam->max_dist;
    if (radial_dist > max_radius)
        radial_dist = max_radius;
    fx32 curr_radius = cam->current_dist;
    if (radial_dist > curr_radius)
        cam->current_dist = curr_radius + ((radial_dist - curr_radius) >> 1);
    else if (max_radius < curr_radius)
        cam->current_dist = curr_radius + ((max_radius - curr_radius) >> 1);
}
