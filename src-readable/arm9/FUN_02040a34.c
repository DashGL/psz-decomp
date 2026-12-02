// FUN_02040a34 - readable. matched: src/arm9/FUN_02040a34.c
/* Base destructor for area camera node variant B, releasing base camera state. */
#include <psz_stage_ext.h>

void *AreaCamNodeB_Dtor(void *cam_node)
{
    StageExt_AreaCamBaseRelease(cam_node);
    return cam_node;
}
