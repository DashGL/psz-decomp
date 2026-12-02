// FUN_02040a14 - readable. matched: src/arm9/FUN_02040a14.c
/* Base destructor for area camera node variant A, releasing base camera state. */
#include <psz_stage_ext.h>

void *AreaCamNodeA_Dtor(void *cam_node)
{
    StageExt_AreaCamBaseRelease(cam_node);
    return cam_node;
}
