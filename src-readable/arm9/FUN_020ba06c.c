// FUN_020ba06c - readable. matched: src/arm9/FUN_020ba06c.c
/* Deleting destructor for the global task manager clearing the singleton and freeing memory. */
#include <psz_engine_v2.h>

void *TaskMgr_Delete(void *mgr)
{
    g_TaskMgrInst = 0;
    TaskMgrBase_Dtor(mgr);
    TaskMem_Free(mgr);
    return mgr;
}
