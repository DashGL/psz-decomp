// FUN_0209941c - readable. matched: src/arm9/FUN_0209941c.c
/* Destroy and free the singleton NpcDataMgr instance and clear its global pointer. */
#include <psz_net_ext.h>

extern NpcDataMgr *g_NpcDataMgr;

void NpcDataMgr_Destroy(void)
{
    NpcDataMgr *mgr = g_NpcDataMgr;

    if (mgr) {
        if (mgr) {
            if (mgr) {
                NpcDataMgr_Dtor(mgr);
                psz_delete(mgr);
            }
            g_NpcDataMgr = 0;
        }
    }
}
