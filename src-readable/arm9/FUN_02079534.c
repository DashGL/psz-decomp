// FUN_02079534 - readable. matched: src/arm9/FUN_02079534.c
/* Compute orbital eye, target, and up vectors for the quest camera from its active preset. */
#include <psz_gameplay_v5.h>

void QuestCam_UpdatePresetOrbit(QuestCamera *cam)
{
    QuestCamPreset *preset = &cam->presets[cam->preset_idx];
    s32 pitch_idx = GP5_TRIG_PAIR_INDEX(preset->pitch);
    s32 yaw_idx = GP5_TRIG_PAIR_INDEX(cam->yaw);
    s32 sin_pitch, cos_pitch, sin_yaw, cos_yaw;

    cam->eye.x = 0;
    sin_pitch = GP5_TRIG_SIN(g_TrigSinCosTable, pitch_idx);
    cam->eye.y = (sin_pitch * preset->distance) >> FX32_SHIFT;
    cos_pitch = GP5_TRIG_COS(g_TrigSinCosTable, pitch_idx);
    cam->eye.z = (cos_pitch * preset->distance) >> FX32_SHIFT;
    sin_yaw = GP5_TRIG_SIN(g_TrigSinCosTable, yaw_idx);
    cam->eye.x = (cam->eye.z * sin_yaw) >> FX32_SHIFT;
    cos_yaw = GP5_TRIG_COS(g_TrigSinCosTable, yaw_idx);
    cam->eye.z = (cam->eye.z * cos_yaw) >> FX32_SHIFT;
    cam->up.x = 0;
    cam->up.y = FX32_ONE;
    cam->up.z = 0;
    cam->target.x = cam->focus.x;
    cam->target.y = cam->focus.y + preset->height_offset;
    cam->target.z = cam->focus.z;
    cam->eye.x += cam->focus.x;
    cam->eye.y += cam->focus.y + preset->height_offset;
    cam->eye.z += cam->focus.z;
}
