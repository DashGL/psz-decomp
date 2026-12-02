// FUN_020ba4cc - readable. matched: src/arm9/FUN_020ba4cc.c
/* Return the number of pending tasks tracked by the global AsyncTaskManager. */
#include <psz_engine.h>

s32 AsyncTaskMgr_GetPendingCount(void)
{
    return g_AsyncTaskMgrGlobals.pending_count;
}
