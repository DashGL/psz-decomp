// FUN_0207942c - readable. matched: src/arm9/FUN_0207942c.c
/* Release the base area-camera node for a quest camera node and return self. */
#include <psz_gameplay_v2.h>

void *QuestCamNode_Dtor(void *cam_node)
{
    Gp2_AreaCamBaseDtor(cam_node);
    return cam_node;
}
