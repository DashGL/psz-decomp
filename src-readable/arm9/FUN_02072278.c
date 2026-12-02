// FUN_02072278 - readable. matched: src/arm9/FUN_02072278.c
/* Construct an event camera, apply preset zero, and compute its initial orbital transform. */
#include <psz_gameplay_v5.h>

FieldCamera *EventCam_Ctor(FieldCamera *cam)
{
    CameraBase_Ctor(cam);
    cam->vtable = g_EventCamVtable;
    cam->preset_idx = 0;
    cam->target_y_offset = 0;
    cam->event_mode_flags = 0;
    EventCam_ApplyPreset(cam, cam->preset_idx);
    {
        s32 pitch_idx = GP5_TRIG_PAIR_INDEX(cam->pitch);
        s32 yaw_idx = GP5_TRIG_PAIR_INDEX(cam->yaw);
        s32 sin_yaw = GP5_TRIG_SIN(g_TrigSinCosTable, yaw_idx);
        s32 cos_yaw = GP5_TRIG_COS(g_TrigSinCosTable, yaw_idx);
        s32 roll_idx = GP5_TRIG_PAIR_INDEX(cam->roll);
        s32 cos_pitch = GP5_TRIG_COS(g_TrigSinCosTable, pitch_idx);
        s32 sin_roll;

        cam->eye.x = (cos_pitch * cam->distance) >> FX32_SHIFT;
        {
            s32 sin_pitch = GP5_TRIG_SIN(g_TrigSinCosTable, pitch_idx);
            cam->eye.y = (sin_pitch * cam->distance) >> FX32_SHIFT;
        }
        cam->eye.z = (cos_pitch * cam->distance) >> FX32_SHIFT;
        cam->eye.x = (cam->eye.x * sin_yaw + cam->target.x) >> FX32_SHIFT;
        cam->eye.y = cam->eye.y + cam->target.y;
        cam->eye.z = (cam->eye.z * cos_yaw + cam->target.z) >> FX32_SHIFT;
        sin_roll = GP5_TRIG_SIN(g_TrigSinCosTable, roll_idx);
        cam->up.x = GP5_FX32_MUL(sin_roll, cos_yaw);
        cam->up.y = GP5_TRIG_COS(g_TrigSinCosTable, roll_idx);
        cam->up.z = -GP5_FX32_MUL(sin_roll, sin_yaw);
        cam->target.x = cam->focus.x;
        cam->target.y = cam->focus.y + cam->target_y_offset;
        cam->target.z = cam->focus.z;
        cam->eye.x += cam->focus.x;
        cam->eye.y += cam->focus.y;
        cam->eye.z += cam->focus.z;
    }
    return cam;
}
