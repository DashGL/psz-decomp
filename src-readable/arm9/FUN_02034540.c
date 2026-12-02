// FUN_02034540 - readable. matched: src/arm9/FUN_02034540.c
/* Reset the scene controller's embedded camera parameter block. */
#include <psz_stage_col.h>

void StageCamera_ResetParams(StageSceneCtrl *scene_ctrl)
{
    StageCamera_ResetImpl(scene_ctrl->cam_params);
}
