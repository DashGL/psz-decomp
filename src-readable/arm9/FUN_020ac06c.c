// FUN_020ac06c - readable. matched: src/arm9/FUN_020ac06c.c
/* Project a candidate orbit step around a center point, test map collision, and output the wrapped yaw if valid. */
#include <psz_ui_v5.h>

s32 EnemyOrbit_TestStepCollision(EnemyOrbitObj *orbit, const VecFx32 *center_pos, s32 base_angle, s32 angle_delta, u16 *out_yaw)
{
    VecFx32 probe_pos;
    u16 wrapped_yaw;
    s32 step_valid = 0;
    s32 next_angle = base_angle + angle_delta;
    s32 trig_idx, radius, target_x, target_z;

    if (next_angle > ENEMY_ORBIT_HALF_TURN)
        next_angle = -(ENEMY_ORBIT_FULL_TURN - next_angle);
    else if (next_angle < -ENEMY_ORBIT_HALF_TURN)
        next_angle += ENEMY_ORBIT_FULL_TURN;
    wrapped_yaw = UI_TO_U16(next_angle);
    trig_idx = (wrapped_yaw >> ENEMY_ORBIT_ANGLE_SHIFT) * 2;
    radius = orbit->orbit_radius;
    target_x = center_pos->x + ((g_SinCosTable[trig_idx] * radius) >> ENEMY_ORBIT_FX32_SHIFT);
    target_z = center_pos->z + ((g_SinCosTable[trig_idx + 1] * radius) >> ENEMY_ORBIT_FX32_SHIFT);
    target_x += orbit->offset_x;
    target_z += orbit->offset_z;
    probe_pos.x = target_x;
    probe_pos.y = 0;
    probe_pos.z = target_z;
    if (StageMap_TestPointCollision(&probe_pos, ENEMY_ORBIT_COLL_MASK)) {
        *out_yaw = wrapped_yaw;
        step_valid = 1;
    }
    return step_valid;
}
