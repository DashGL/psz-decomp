// FUN_02040614 - readable. matched: src/arm9/FUN_02040614.c
/* Recompute an orbit camera's eye position, up vector, and anchor target from pitch, yaw, and roll. */
#include <psz_stage_v5.h>

void OrbitCamera_UpdateBasisV5(OrbitCameraV5 *cam)
{
    s32 pitch_idx = (cam->pitch >> CAMERA_ANGLE_SHIFT) * 2;
    s32 yaw_idx = (cam->yaw >> CAMERA_ANGLE_SHIFT) * 2;
    s16 sin_yaw = g_StageSinCosLutV5[yaw_idx];
    s16 cos_yaw = g_StageSinCosLutV5[yaw_idx + 1];
    s32 roll_idx = (cam->roll >> CAMERA_ANGLE_SHIFT) * 2;
    s16 cos_pitch = g_StageSinCosLutV5[pitch_idx + 1];
    s16 sin_roll;

    cam->eye_pos.x = (cos_pitch * cam->orbit_dist) >> FX32_SHIFT;
    {
        s16 sin_pitch = g_StageSinCosLutV5[pitch_idx];
        cam->eye_pos.y = (sin_pitch * cam->orbit_dist) >> FX32_SHIFT;
    }
    cam->eye_pos.z = (cos_pitch * cam->orbit_dist) >> FX32_SHIFT;
    cam->eye_pos.x = (cam->target_pos.x + cam->eye_pos.x * sin_yaw) >> FX32_SHIFT;
    cam->eye_pos.y += cam->target_pos.y;
    cam->eye_pos.z = (cam->target_pos.z + cam->eye_pos.z * cos_yaw) >> FX32_SHIFT;

    sin_roll = g_StageSinCosLutV5[roll_idx];
    cam->up_vec.x = STAGE_V5_FX_MUL(sin_roll, cos_yaw);
    cam->up_vec.y = g_StageSinCosLutV5[roll_idx + 1];
    cam->up_vec.z = -STAGE_V5_FX_MUL(sin_roll, sin_yaw);

    cam->target_pos.x = cam->anchor_pos.x;
    cam->target_pos.z = cam->anchor_pos.z;
    cam->eye_pos.x += cam->anchor_pos.x;
    cam->eye_pos.y += cam->anchor_pos.y;
    cam->eye_pos.z += cam->anchor_pos.z;
}
