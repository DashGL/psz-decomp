// FUN_020173c0 - readable. matched: src/arm9/FUN_020173c0.c
/* Rasterize a font glyph onto a 1D-mapped NNS_G2d character canvas by blitting intersecting 8x8 tiles. */
#include "psz_arm_tail_v1.h"
#pragma opt_common_subs off

void NNS_G2dCharCanvasDrawGlyph1D(const At1G2dCanvas1D *canvas, void **font, int x, int y, u32 palette, const At1G2dFontGlyph *glyph)
{
    int tile_bytes = (canvas->depth * 64) / 8;
    u32 glyph_w = glyph->metrics[1];
    u32 canvas_w = canvas->hdr.width;
    u32 canvas_h = canvas->hdr.height;
    u8 *char_base = canvas->hdr.pixels;
    const u8 *font_info = AT1_G2D_FONT_INFO(font);
    u32 glyph_h = font_info[1];
    u32 left, top, right, bottom, cols, rows;
    int sum_x, sum_y, cur_x, end_x, end_y;
    At1G2dBlitInfo blit;
    u8 *tile_dst;
    int row_skip;

    if (!glyph_w)
        return;
    sum_x = x + AT1_INT(glyph_w);
    if (sum_x < 0)
        return;
    sum_y = y + AT1_INT(glyph_h);
    if (sum_y < 0)
        return;
    left = (x <= 0) ? 0 : (AT1_U32(x) >> 3);
    top = (y <= 0) ? 0 : (AT1_U32(y) >> 3);
    right = ((AT1_U32(sum_x + 7) >> 3) < canvas_w) ? (AT1_U32(sum_x + 7) >> 3) : canvas_w;
    bottom = ((AT1_U32(sum_y + 7) >> 3) < canvas_h) ? (AT1_U32(sum_y + 7) >> 3) : canvas_h;
    cols = right - left;
    rows = bottom - top;
    if (AT1_INT(cols) < 0 || AT1_INT(rows) < 0)
        return;
    {
        u32 pitch = canvas->pitch;
        tile_dst = char_base + tile_bytes * AT1_INT(pitch * top + left);
        row_skip = tile_bytes * AT1_INT(pitch - cols);
    }
    if (x >= 0)
        x &= 7;
    if (y >= 0)
        y &= 7;
    end_x = x - AT1_INT(cols << 3);
    end_y = y - AT1_INT(rows << 3);
    blit.source = glyph->pixels;
    blit.width = AT1_INT(glyph_w);
    blit.height = AT1_INT(glyph_h);
    blit.palette = palette - 1;
    {
        u8 bpp = AT1_G2D_FONT_INFO(font)[6];
        blit.input_bits = bpp;
        blit.output_bits = canvas->depth;
        blit.stride_bits = bpp * AT1_G2D_FONT_INFO(font)[0];
    }
    for (; y > end_y; y -= 8) {
        blit.y = y;
        for (cur_x = x; cur_x > end_x; cur_x -= 8) {
            blit.destination = AT1_U32_PTR(tile_dst);
            blit.x = cur_x;
            NNSi_G2dCharCanvasBlitGlyph(&blit);
            tile_dst += tile_bytes;
        }
        tile_dst += row_skip;
    }
}
