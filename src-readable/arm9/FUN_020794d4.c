// FUN_020794d4 - readable. matched: src/arm9/FUN_020794d4.c
/* Reset quest camera accumulator fields, restore base angles and state, and invoke virtual refresh. */
#include <psz_game_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void QuestCamera_ResetAndRefresh(G6RefreshSlot30VObj *cam_obj)
{
    G6QuestCameraView *cam = G6_AS_QUEST_CAM_VIEW(cam_obj);

    cam->reset_a = 0;
    cam->reset_b = 0;
    QuestCamera_CopyAngles(cam->cur_angles, cam->base_angles);
    cam->saved_state = cam->base_state;
    cam_obj->refresh();
}

#ifdef __cplusplus
}
#endif
