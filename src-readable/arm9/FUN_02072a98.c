// FUN_02072a98 - readable. matched: src/arm9/FUN_02072a98.c
/* Lazily allocate and construct the global NetFlowMgr instance if not already created. */
#include <psz_gameplay_v3.h>

void NetFlowMgr_EnsureGlobal(void)
{
    if (!g_NetFlowGlobals.mgr) {
        NetFlowMgr *mgr = psz_new(sizeof(NetFlowMgr));
        if (mgr)
            mgr = NetFlowMgr_Ctor(mgr);
        g_NetFlowGlobals.mgr = mgr;
    }
}
