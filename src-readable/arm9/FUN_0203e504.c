// FUN_0203e504 - readable. matched: src/arm9/FUN_0203e504.c
/* Bind the default stage scene reset data into slot 0 of the resource manager if initialized. */
#include <psz_stage_v4.h>

void StageScene_ResetActivePlayer(void)
{
    void *res_mgr = g_ResMgrV4;
    if (res_mgr)
        StageScene_BindSlotDataV4(res_mgr, 0, g_StageSceneResetDataV4, 0);
}
