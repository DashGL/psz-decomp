// FUN_020ba234 - readable. matched: src/arm9/FUN_020ba234.c
/* Return 1 if the global TaskMgr singleton exists and has an active task. */
#include <psz_engine_v2.h>

s32 TaskMgr_HasActiveTask(void)
{
    TaskObj *mgr = g_TaskMgrInst;

    if (mgr) {
        if (TaskMgr_FindActive(mgr))
            return 1;
        return 0;
    }
    return 0;
}
