// FUN_020c394c - readable. matched: src/arm9/FUN_020c394c.c
/* Destruct a FontManager instance, unload its font buffer, and free the object. */
#include <psz_engine_v3.h>

FontManager *FontMgr_Delete(FontManager *mgr)
{
    mgr->vtbl = g_FontMgrVtbl;
    FontMgr_Unload(mgr);
    psz_delete(mgr);
    return mgr;
}
