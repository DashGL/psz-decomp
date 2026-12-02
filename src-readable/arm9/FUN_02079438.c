// FUN_02079438 - readable. matched: src/arm9/FUN_02079438.c
/* Release the base area-camera node, delete the quest camera node, and return self. */
#include <psz_gameplay_v2.h>

void *QuestCamNode_Delete(void *cam_node)
{
    Gp2_AreaCamBaseDtor(cam_node);
    psz_delete(cam_node);
    return cam_node;
}
