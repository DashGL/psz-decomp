// FUN_0209a888 - readable. matched: src/arm9/FUN_0209a888.c
/* Destroy and free the singleton WorldEventMgr instance and clear its global pointer. */
#include <psz_net_ext.h>

extern WorldEventMgrExt *g_WorldEventMgr;

void WorldEventMgr_Destroy(void)
{
    WorldEventMgrExt *mgr = g_WorldEventMgr;

    if (mgr) {
        if (mgr) {
            if (mgr) {
                WorldEventMgr_Dtor(mgr);
                psz_delete(mgr);
            }
            g_WorldEventMgr = 0;
        }
    }
}
