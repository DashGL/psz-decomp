// FUN_020ba038 - readable. matched: src/arm9/FUN_020ba038.c
/* Construct the async file manager node and register it as the global singleton. */
#include <psz_engine_v4.h>

AsyncTaskNode *AsyncFileMgr_Ctor(AsyncTaskNode *mgr, void *parent)
{
    TaskNode_Ctor(mgr, parent);
    mgr->vtbl = ENG4_VTBL_PTR(g_AsyncFileMgrVtbl);
    g_AsyncFileMgr = mgr;
    return mgr;
}
