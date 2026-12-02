// FUN_020c1fe0 - readable. matched: src/arm9/FUN_020c1fe0.c
/* Allocate the global 2D resource manager singleton if absent and initialize its slot table. */
#include <psz_engine_v4.h>

void G2dResMgr_InitInstance(void)
{
    if (!g_G2dResMgr) {
        G2dResMgr *mgr = psz_new(G2D_RES_MGR_ALLOC_SIZE);

        if (mgr)
            mgr = G2dResMgr_Ctor(mgr);
        g_G2dResMgr = mgr;
    }
    G2dResMgr_InitSlots(g_G2dResMgr);
}
