// FUN_02016d80 - readable. matched: src/arm9/FUN_02016d80.c
/* Measure the pixel width of a single line of text using the font's character reader and widths. */
#include <psz_sdk_arm_v3.h>

s32 NNS_G2dTextCanvasGetStringWidth(NnsV3G2dFont *font, s32 h_space, s32 str_addr, s32 *out_next_line)
{
    s32 cursor = str_addr;
    s32 total_width = 0;
    NnsV3G2dFontReadCharFn read_char = font->read_char_cb;
    s32 ch;

    while ((ch = read_char(&cursor))) {
        s32 glyph_idx;
        s8 *widths;
        if (ch == MSL_CHAR_LF)
            break;
        glyph_idx = NNS_G2dFontFindGlyphIndex(font, ch);
        if (glyph_idx == NNS_V3_G2D_FONT_GLYPH_INVALID)
            glyph_idx = font->info[1];
        widths = NNS_G2dFontGetCharWidthsFromIndex(font, glyph_idx);
        total_width += h_space + widths[2];
    }
    if (out_next_line)
        *out_next_line = (ch == MSL_CHAR_LF) ? cursor : 0;
    if (total_width > 0)
        total_width -= h_space;
    return total_width;
}
