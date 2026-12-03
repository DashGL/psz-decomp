// FUN_02016cec - readable. matched: src/arm9/FUN_02016cec.c
/* Search a font's code-map chain for a character code and return its glyph index or 0xffff. */
#include <psz_sdk_arm_v2.h>

s32 NNS_G2dFontFindGlyphIndex(NnsV2G2dFont *font, u16 char_code)
{
    NnsV2G2dFontCodeMap *cmap;

    for (cmap = font->info->cmap_list; cmap; cmap = cmap->next) {
        if (cmap->ccode_begin <= char_code && char_code <= cmap->ccode_end)
            return NNSi_G2dFontGetGlyphIndexFromMap(cmap, char_code);
    }
    return NNS_G2D_FONT_GLYPH_INVALID;
}
