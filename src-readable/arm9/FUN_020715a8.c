// FUN_020715a8 - readable. matched: src/arm9/FUN_020715a8.c
/* Construct a field camera instance with default orbit angles, distance, and initial eye vectors. */
#include <psz_gameplay_v5.h>

FieldCamera *FieldCam_CtorA(FieldCamera *cam)
{
    CameraBase_Ctor(cam);
    cam->vtable = g_FieldCamVtable;
    cam->preset_idx = 0;
    cam->target_y_offset = 0;
    cam->yaw_min = 0;
    cam->yaw_max = FIELD_CAM_DEFAULT_YAW_LIMIT;
    cam->_unk98 = 0;
    cam->shake_amp = 0;
    cam->shake_frames = 0;
    cam->pitch = FIELD_CAM_DEFAULT_PITCH;
    cam->yaw = 0;
    cam->roll = 0;
    cam->distance = FIELD_CAM_DEFAULT_DIST;
    cam->base_distance = FIELD_CAM_DEFAULT_DIST;
    cam->zoom_vel = 0;
    {
        s32 pitch_idx = GP5_TRIG_PAIR_INDEX(cam->pitch);
        s32 yaw_idx = GP5_TRIG_PAIR_INDEX(cam->yaw);
        s32 sin_yaw = GP5_TRIG_SIN(g_TrigSinCosTable, yaw_idx);
        s32 cos_yaw = GP5_TRIG_COS(g_TrigSinCosTable, yaw_idx);
        s32 roll_idx = GP5_TRIG_PAIR_INDEX(cam->roll);
        s32 cos_pitch = GP5_TRIG_COS(g_TrigSinCosTable, pitch_idx);
        s32 sin_pitch;
        s32 sin_roll;

        cam->eye.x = (cos_pitch * cam->distance) >> FX32_SHIFT;
        sin_pitch = GP5_TRIG_SIN(g_TrigSinCosTable, pitch_idx);
        cam->eye.y = (sin_pitch * cam->distance) >> FX32_SHIFT;
        cam->eye.z = (cos_pitch * cam->distance) >> FX32_SHIFT;
        cam->eye.x = (cam->target.x + cam->eye.x * sin_yaw) >> FX32_SHIFT;
        cam->eye.y += cam->target.y;
        cam->eye.z = (cam->target.z + cam->eye.z * cos_yaw) >> FX32_SHIFT;
        sin_roll = GP5_TRIG_SIN(g_TrigSinCosTable, roll_idx);
        cam->up.x = GP5_FX32_MUL(sin_roll, cos_yaw);
        cam->up.y = GP5_TRIG_COS(g_TrigSinCosTable, roll_idx);
        cam->up.z = -GP5_FX32_MUL(sin_roll, sin_yaw);
        cam->target.x = cam->focus.x;
        cam->target.z = cam->focus.z;
        cam->eye.x += cam->focus.x;
        cam->eye.y += cam->focus.y;
        cam->eye.z += cam->focus.z;
        cam->cam_flags |= FIELD_CAM_FLAG_READY;
    }
    return cam;
}
