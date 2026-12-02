// FUN_020c3a50 - readable. matched: src/arm9/FUN_020c3a50.c
/* Destroy the active FontManager singleton and clear its global pointer. */
#include <psz_engine_v3.h>

void FontMgr_DestroyInstance(void)
{
    FontManager *mgr = g_FontMgr;

    if (mgr) {
        ENG3_SAFE_VTABLE_DESTROY_2X(mgr);
        g_FontMgr = 0;
    }
}
