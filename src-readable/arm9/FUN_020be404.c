// FUN_020be404 - readable. matched: src/arm9/FUN_020be404.c
/* Create the global 2D collision node pool and allocate the 2D collision manager singleton. */
#include <psz_engine_v4.h>

s32 Col2DMgr_Create(void)
{
    Col2DMgr *mgr;

    Col2DPool_Create();
    mgr = psz_new(COL2D_MGR_ALLOC_SIZE);
    if (mgr)
        mgr = Col2DMgr_Ctor(mgr);
    g_Col2DMgr = mgr;
    return 1;
}
