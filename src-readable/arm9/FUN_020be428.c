// FUN_020be428 - readable. matched: src/arm9/FUN_020be428.c
/* Clear and delete the global 2D collision manager singleton, then destroy its node pool. */
#include <psz_engine_v4.h>

void Col2DMgr_Destroy(void)
{
    Col2DMgr *mgr = g_Col2DMgr;

    if (mgr) {
        if (mgr) {
            Col2DMgr_ClearAllSlots(mgr);
            psz_delete(mgr);
        }
        g_Col2DMgr = 0;
    }
    Col2DPool_Destroy();
}
