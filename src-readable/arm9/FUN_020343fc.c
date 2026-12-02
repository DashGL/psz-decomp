// FUN_020343fc - readable. matched: src/arm9/FUN_020343fc.c
/* Update the active global stage camera object when one is installed. */
#include <psz_stage_col.h>

void StageCamera_UpdateGlobal(void)
{
    void *camera = g_StageCamGlobal.active_camera;
    if (camera)
        StageCamera_UpdateObj(camera);
}
