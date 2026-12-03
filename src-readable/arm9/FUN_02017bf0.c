// FUN_02017bf0 - readable. matched: src/arm9/FUN_02017bf0.c
/* Look up a font glyph, adjust draw coordinates for glyph rotation mode, draw it, and return its advance width. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G2dCharCanvasDrawChar(void *canvas_ptr, NnsV4G2dFont *font_arg, s32 pos_x, s32 pos_y, s32 color, u16 char_code)
{
    NnsV4G2dCharCanvas *canvas = canvas_ptr;
    NnsV4G2dFontFull *font = SDK_V4_PTR(font_arg);
    u32 glyph_idx = NNS_V4_G2dFontFindGlyphIdx(font, char_code);
    s8 *widths;
    void *glyph_pair[2];

    if (glyph_idx == NNS_V4_G2D_GLYPH_NOT_FOUND)
        glyph_idx = font->resource->alter_char_idx;
    widths = NNS_V4_G2dFontGetCharWidths(font, glyph_idx);
    glyph_pair[0] = widths;
    {
        NnsV4G2dFontGlyphTable *cglp = font->resource->cglp;
        glyph_pair[1] = cglp->glyph_data + glyph_idx * cglp->cell_size;
    }
    {
        NnsV4G2dFontGlyphTable *cglp = font->resource->cglp;
        switch (cglp->rotate_mode) {
        case 0:
        case 7:
            pos_x += widths[0];
            break;
        case 1:
        case 2:
            pos_x -= cglp->cell_width;
            pos_y += widths[0];
            break;
        case 3:
        case 4:
            pos_x -= widths[0] + SDK_V4_U8(widths[1]);
            pos_y -= cglp->cell_height;
            break;
        case 5:
        case 6:
            pos_y -= widths[0] + cglp->cell_height;
            break;
        }
    }
    (*canvas->draw_glyph_fn)(canvas, font, pos_x, pos_y, color, glyph_pair);
    return SDK_V4_S8_PTR(glyph_pair[0])[2];
}
