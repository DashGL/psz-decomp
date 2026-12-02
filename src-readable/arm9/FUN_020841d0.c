// FUN_020841d0 - readable. matched: src/arm9/FUN_020841d0.c
/* Sync area camera eye/target from the active field camera (mode 0) and apply preset row (0..4). */
#include <psz_gameplay_v5.h>

void AreaCam_ApplyPresetMode(AreaCamera *cam, s32 preset_mode)
{
    VecFx32 cur_eye;
    VecFx32 cur_target;

    if (preset_mode == 0 && g_FieldCamMgr) {
        FieldCamera *active_cam = g_FieldCamMgr->cameras[g_FieldCamMgr->active_cam_idx];

        if (active_cam) {
            cur_eye = active_cam->eye;
            Vec3_Assign(&cam->eye, &cur_eye);
            cur_target = active_cam->target;
            Vec3_Assign(&cam->target, &cur_target);
        }
    }
    if (preset_mode >= 0 && preset_mode < AREACAM_PRESET_COUNT) {
        cam->preset_mode = preset_mode;
        cam->preset_target.x = g_AreaCamPresetTable[preset_mode].target_x;
        cam->preset_target.y = g_AreaCamPresetTable[preset_mode].target_y;
        cam->preset_target.z = g_AreaCamPresetTable[preset_mode].target_z;
        cam->preset_offset.x = g_AreaCamPresetTable[preset_mode].offset_x;
        cam->preset_offset.y = g_AreaCamPresetTable[preset_mode].offset_y;
        cam->preset_offset.z = g_AreaCamPresetTable[preset_mode].offset_z;
    }
}
