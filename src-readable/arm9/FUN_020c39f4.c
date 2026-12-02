// FUN_020c39f4 - readable. matched: src/arm9/FUN_020c39f4.c
/* Return 1 if the loaded font contains a valid glyph index for char_code. */
#include <psz_engine_v3.h>

s32 FontMgr_HasGlyph(FontManager *mgr, u32 char_code)
{
    void *font_handle = FontMgr_GetFontHandle(mgr);

    if (font_handle) {
        if (Font_LookupGlyphIndex(font_handle, char_code) != GLYPH_NOT_FOUND)
            return 1;
        return 0;
    }
    return 0;
}
