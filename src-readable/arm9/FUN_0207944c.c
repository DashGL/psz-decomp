// FUN_0207944c - readable. matched: src/arm9/FUN_0207944c.c
/* Reset a quest camera controller's near/far presets, focus offset, roll angle, and enabled flag. */
#include <psz_gameplay_v4.h>

void QuestCamCtrl_ResetPresets(QuestCamCtrl *cam)
{
    Gp4_QuestCamCopyRot(cam->presets[0].rot_data, g_QuestCamDefaultRot);
    cam->presets[0].dist = QUEST_CAM_DIST_NEAR;
    cam->presets[0].fov = QUEST_CAM_FOV_UNIT;
    Gp4_QuestCamCopyRot(cam->presets[1].rot_data, g_QuestCamDefaultRot);
    cam->presets[1].dist = QUEST_CAM_DIST_FAR;
    cam->presets[1].fov = GP4_FX32_MUL(cam->fov_scale, QUEST_CAM_FOV_FAR_NUM);
    cam->focus_x = 0;
    cam->focus_y = 0;
    cam->focus_z = 0;
    cam->roll_angle = 0;
    cam->enabled = 1;
}
