// FUN_020ba0a4 - readable. matched: src/arm9/FUN_020ba0a4.c
/* Destroy the global TaskMgr singleton via its virtual destructor if present. */
#include <psz_engine_v2.h>

void TaskMgr_DestroyGlobal(void)
{
    TaskObj *mgr = g_TaskMgrInst;

    if (mgr)
        ENG2_SAFE_DESTROY_OBJ(mgr);
}
