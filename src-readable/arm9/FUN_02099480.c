// FUN_02099480 - readable. matched: src/arm9/FUN_02099480.c
/* Release an entry through the singleton NpcDataMgr if the manager is currently alive. */
#include <psz_net_ext.h>

extern NpcDataMgr *g_NpcDataMgr;

void NpcDataMgr_ReleaseEntry(void *entry_ptr)
{
    NpcDataMgr *mgr = g_NpcDataMgr;

    if (mgr)
        NpcDataMgr_ReleaseInternal(mgr, entry_ptr);
}
