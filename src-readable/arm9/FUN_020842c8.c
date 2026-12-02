// FUN_020842c8 - readable. matched: src/arm9/FUN_020842c8.c
/* Invoke virtual slot 30 refresh on an area camera node and run base camera update. */
#include <psz_game_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void AreaCamNode_RefreshAndUpdate(G6RefreshSlot30VObj *cam_node)
{
    cam_node->refresh();
    AreaCam_BaseUpdate(cam_node);
}

#ifdef __cplusplus
}
#endif
