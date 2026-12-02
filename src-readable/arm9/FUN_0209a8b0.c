// FUN_0209a8b0 - readable. matched: src/arm9/FUN_0209a8b0.c
/* Clean up WorldEventMgr state, free its optional node buffer, and return the manager pointer. */
#include <psz_net_ext.h>

WorldEventMgrExt *WorldEventMgr_Dtor(WorldEventMgrExt *mgr)
{
    WorldEventMgr_Cleanup(mgr);
    if (mgr->node_buf) {
        psz_delete_buf(mgr->node_buf);
        mgr->node_buf = 0;
    }
    return mgr;
}
