// FUN_020ba258 - readable. matched: src/arm9/FUN_020ba258.c
/* Advance the global AsyncTaskManager when initialized. */
#include <psz_engine.h>

void AsyncTaskMgr_Update(void)
{
    void *mgr = g_AsyncTaskMgr;

    if (mgr)
        AsyncTaskMgr_Tick(mgr);
}
