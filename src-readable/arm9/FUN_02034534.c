// FUN_02034534 - readable. matched: src/arm9/FUN_02034534.c
/* Forward a camera parameter write to the scene controller's embedded camera parameter block. */
#include <psz_stage_col.h>

void StageCamera_SetParam(StageSceneCtrl *scene_ctrl, s32 param_idx, s32 param_val)
{
    StageCamera_SetParamImpl(scene_ctrl->cam_params, param_idx, param_val);
}
