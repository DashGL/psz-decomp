// FUN_020c1fc8 - readable. matched: src/arm9/FUN_020c1fc8.c
/* Lazily initialize and return the global 2D graphics resource manager singleton. */
#include <psz_engine_v4.h>

G2dResMgr *G2dResMgr_GetInstance(void)
{
    if (!g_G2dResMgr)
        G2dResMgr_InitInstance();
    return g_G2dResMgr;
}
