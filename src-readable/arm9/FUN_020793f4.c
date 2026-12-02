// FUN_020793f4 - readable. matched: src/arm9/FUN_020793f4.c
/* Construct a quest cutscene camera controller, initialize its vtable, and load default presets. */
#include <psz_gameplay_v4.h>

QuestCamCtrl *QuestCamCtrl_Ctor(QuestCamCtrl *cam)
{
    Gp4_CamBaseCtor(cam);
    cam->vtable = g_QuestCamCtrlVtbl;
    cam->mode = 0;
    cam->prev_mode = 0;
    cam->enabled = 1;
    cam->fov_scale = QUEST_CAM_FOV_UNIT;
    QuestCamCtrl_ResetPresets(cam);
    return cam;
}
