// FUN_020711bc - readable. matched: src/arm9/FUN_020711bc.c
/* Compute the damped orbital eye, target, and up vectors for the field camera with active shake. */
#include <psz_gameplay_v5.h>

void FieldCam_UpdateOrbit(FieldCamera *cam)
{
    VecFx32 saved_focus = cam->focus;
    s32 had_shake = FieldCam_ApplyShakeOffset(cam, &cam->focus);
    s32 pitch_idx = GP5_TRIG_PAIR_INDEX(cam->pitch);
    s32 yaw_idx = GP5_TRIG_PAIR_INDEX(cam->yaw);
    s16 sin_yaw = GP5_TRIG_SIN(g_TrigSinCosTable, yaw_idx);
    s16 cos_yaw = GP5_TRIG_COS(g_TrigSinCosTable, yaw_idx);
    s32 roll_idx = GP5_TRIG_PAIR_INDEX(cam->roll);
    s16 cos_pitch = GP5_TRIG_COS(g_TrigSinCosTable, pitch_idx);
    s16 sin_roll;

    cam->eye.x = (cos_pitch * cam->distance) >> FX32_SHIFT;
    {
        s32 sin_pitch = GP5_TRIG_SIN(g_TrigSinCosTable, pitch_idx);
        cam->eye.y = (sin_pitch * cam->distance) >> FX32_SHIFT;
    }
    cam->eye.z = (cos_pitch * cam->distance) >> FX32_SHIFT;
    sin_roll = GP5_TRIG_SIN(g_TrigSinCosTable, roll_idx);
    cam->up.x = GP5_FX32_MUL(sin_roll, cos_yaw);
    cam->up.y = GP5_TRIG_COS(g_TrigSinCosTable, roll_idx);
    cam->up.z = -GP5_FX32_MUL(sin_roll, sin_yaw);
    cam->target.x += (cam->focus.x - cam->target.x) >> 1;
    cam->target.z += (cam->focus.z - cam->target.z) >> 1;
    cam->eye.x = (cam->target.x + cam->eye.x * sin_yaw) >> FX32_SHIFT;
    cam->eye.y += cam->target.y;
    cam->eye.z = (cam->target.z + cam->eye.z * cos_yaw) >> FX32_SHIFT;
    cam->eye.x += cam->target.x;
    cam->eye.y += cam->focus.y;
    cam->eye.z += cam->target.z;
    if (had_shake) {
        cam->focus.x = saved_focus.x;
        cam->focus.y = saved_focus.y;
        cam->focus.z = saved_focus.z;
    }
}
