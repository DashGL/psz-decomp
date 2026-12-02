// FUN_0203352c - readable. matched: src/arm9/FUN_0203352c.c
/* Reset the active global stage manager and clear the stage lock state word. */
#include <psz_stage_v2.h>

void StageMgr_ResetGlobal(void)
{
    void *stage_mgr = g_StageManager;
    if (stage_mgr)
        StageMgr_Reset(stage_mgr);
    g_StageLockState = 0;
}
