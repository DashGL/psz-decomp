// FUN_0207970c - readable. matched: src/arm9/FUN_0207970c.c
/* Select a quest camera mode (0..2), update blend speed, and optionally snap to the preset. */
#include <psz_gameplay_v4.h>

void QuestCamCtrl_SetMode(QuestCamCtrl *cam, s32 next_mode, s32 apply_now)
{
    if (next_mode < QUEST_CAM_MODE_COUNT) {
        cam->mode = next_mode;
        cam->blend_speed = GP4_CAM_SPEED_FOR_MODE(cam->mode);
        if (apply_now == 1) {
            Gp4_QuestCamCopyRot(cam->active_rot, cam->presets[cam->mode].rot_data);
            cam->active_dist = cam->presets[cam->mode].dist;
        }
    }
}
