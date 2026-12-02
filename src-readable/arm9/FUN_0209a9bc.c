// FUN_0209a9bc - readable. matched: src/arm9/FUN_0209a9bc.c
/* Reset the active minimap node list on the singleton WorldEventMgr if allocated. */
#include <psz_net_ext.h>

extern WorldEventMgrExt *g_WorldEventMgr;

void WorldEventMgr_ResetActiveList(void)
{
    WorldEventMgrExt *mgr = g_WorldEventMgr;

    if (mgr)
        MinimapNodeList_Reset(mgr, mgr->active_list);
}
