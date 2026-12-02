// FUN_020334c8 - readable. matched: src/arm9/FUN_020334c8.c
/* Pause the active global stage manager instance if one exists. */
#include <psz_stage_v2.h>

void StageMgr_PauseGlobal(void)
{
    void *stage_mgr = g_StageManager;
    if (stage_mgr)
        StageMgr_Pause(stage_mgr);
}
