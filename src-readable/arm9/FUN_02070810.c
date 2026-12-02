// FUN_02070810 - readable. matched: src/arm9/FUN_02070810.c
/* Compute the 16-bit yaw angle from a player actor's position toward a target 3D point. */
#include <psz_action_ui.h>

u16 PlayerAction_CalcYawToTarget(PlayerActionActor *actor, const VecFx32 *target_pos)
{
    VecFx32 origin_pos;
    VecFx32 delta_vec;

    vec3_copy(&origin_pos, &actor->position);
    vec3_set(&delta_vec, target_pos->x - origin_pos.x, target_pos->y - origin_pos.y, target_pos->z - origin_pos.z);
    if (delta_vec.x || delta_vec.y || delta_vec.z)
        VEC_Normalize(&delta_vec, &delta_vec);
    u16 yaw_angle = FX_AcosIdx(delta_vec.z);
    if (delta_vec.x < 0)
        yaw_angle = FULL_TURN_ANGLE_UNITS - yaw_angle;
    return yaw_angle;
}
