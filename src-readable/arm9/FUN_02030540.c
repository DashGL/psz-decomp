// FUN_02030540 - readable. matched: src/arm9/FUN_02030540.c
/* Query the global stage manager for the state associated with a stage object. */
#include <psz_stage_v2.h>

u32 StageObj_QueryManagerState(void *stage_obj)
{
    void *stage_mgr = g_StageManager;
    if (stage_mgr)
        return StageMgr_QueryState(stage_mgr, StageObj_GetManagerKey(stage_obj));
    return 0;
}
