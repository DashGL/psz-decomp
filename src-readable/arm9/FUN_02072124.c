// FUN_02072124 - readable. matched: src/arm9/FUN_02072124.c
/* Load a field camera angle, zoom, and FOV preset by index (0..2) from the ROM preset table. */
#include <psz_gameplay_v4.h>

void FieldCam_ApplyPreset(FieldCamCtrl *cam, s32 preset_idx)
{
    if (preset_idx >= 0 && preset_idx < FIELD_CAM_PRESET_COUNT) {
        cam->preset_idx = preset_idx;
        cam->pitch = GP4_CAM_PRESET_PITCH(preset_idx);
        cam->yaw = GP4_CAM_PRESET_YAW(preset_idx);
        cam->roll = GP4_CAM_PRESET_ROLL(preset_idx);
        cam->zoom_dist = GP4_CAM_PRESET_ZOOM(preset_idx);
        cam->fov_scale = GP4_CAM_PRESET_FOV(preset_idx);
    }
}
