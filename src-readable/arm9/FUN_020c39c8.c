// FUN_020c39c8 - readable. matched: src/arm9/FUN_020c39c8.c
/* Free any loaded font file buffer and clear the active font handle. */
#include <psz_engine_v3.h>

void FontMgr_Unload(FontManager *mgr)
{
    void *buf = mgr->font_buf;

    if (buf) {
        ENG3_SAFE_FREE_ARRAY(mgr->font_buf);
        mgr->font_buf = 0;
        mgr->font_handle = 0;
    }
}
