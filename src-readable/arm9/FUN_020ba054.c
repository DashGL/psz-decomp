// FUN_020ba054 - readable. matched: src/arm9/FUN_020ba054.c
/* Non-deleting destructor for the global task manager clearing the singleton pointer. */
#include <psz_engine_v2.h>

void *TaskMgr_Dtor(void *mgr)
{
    g_TaskMgrInst = 0;
    TaskMgrBase_Dtor(mgr);
    return mgr;
}
