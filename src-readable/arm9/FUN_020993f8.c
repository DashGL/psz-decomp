// FUN_020993f8 - readable. matched: src/arm9/FUN_020993f8.c
/* Lazily allocate and construct the 72-byte singleton NpcDataMgr instance. */
#include <psz_net_ext.h>

extern NpcDataMgr *g_NpcDataMgr;

void NpcDataMgr_Create(void)
{
    if (!g_NpcDataMgr) {
        NpcDataMgr *mgr = psz_new(NPC_DATA_MGR_SIZE);

        if (mgr)
            mgr = NpcDataMgr_Ctor(mgr);
        g_NpcDataMgr = mgr;
    }
}
