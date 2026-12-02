// FUN_020c3a28 - readable. matched: src/arm9/FUN_020c3a28.c
/* Return the FontManager singleton, allocating and constructing it on first use. */
#include <psz_engine_v3.h>

FontManager *FontMgr_GetOrCreate(void)
{
    if (!g_FontMgr) {
        FontManager *created = psz_new(FONT_MGR_ALLOC_SIZE);
        if (created)
            created = FontMgr_Ctor(created);
        g_FontMgr = created;
    }
    return g_FontMgr;
}
