// FUN_020350b0 - readable. matched: src/arm9/FUN_020350b0.c
/* Destroy and free the ground controller's collision sub-handle if allocated. */
#include <psz_stage_v2.h>

void StageGroundCtrl_Destroy(StageGroundCtrl *ctrl)
{
    void *handle = ctrl->sub_handle;
    STAGE_V2_SAFE_DELETE(handle, GroundSubHandle_Dtor, ctrl->sub_handle);
}
