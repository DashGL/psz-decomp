// FUN_02040a20 - readable. matched: src/arm9/FUN_02040a20.c
/* Deleting destructor for area camera node variant A, releasing base state and freeing memory. */
#include <psz_stage_ext.h>

void *AreaCamNodeA_Delete(void *cam_node)
{
    StageExt_AreaCamBaseRelease(cam_node);
    psz_delete(cam_node);
    return cam_node;
}
