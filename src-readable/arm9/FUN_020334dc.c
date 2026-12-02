// FUN_020334dc - readable. matched: src/arm9/FUN_020334dc.c
/* Resume the active global stage manager instance if one exists. */
#include <psz_stage_v2.h>

void StageMgr_ResumeGlobal(void)
{
    void *stage_mgr = g_StageManager;
    if (stage_mgr)
        StageMgr_Resume(stage_mgr);
}
