// FUN_020c3938 - readable. matched: src/arm9/FUN_020c3938.c
/* Destruct a FontManager instance by restoring its vtable and unloading its font buffer. */
#include <psz_engine_v3.h>

FontManager *FontMgr_Dtor(FontManager *mgr)
{
    mgr->vtbl = g_FontMgrVtbl;
    FontMgr_Unload(mgr);
    return mgr;
}
