// FUN_02016d34 - readable. matched: src/arm9/FUN_02016d34.c
/* Look up the 3-byte character-width record for a glyph index, or return the font's default widths. */
#include <psz_sdk_arm_v2.h>

void *NNS_G2dFontGetCharWidthsFromIndex(NnsV2G2dFont *font, u16 glyph_idx)
{
    NnsV2G2dFontWidth *width_blk;

    for (width_blk = font->info->width_list; width_blk; width_blk = width_blk->next) {
        if (width_blk->index_begin <= glyph_idx && glyph_idx <= width_blk->index_end)
            return NNS_V2_FONT_WIDTH_ENTRY(width_blk, glyph_idx);
    }
    return font->info->default_width;
}
