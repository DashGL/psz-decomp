// FUN_02017558 - readable. matched: src/arm9/FUN_02017558.c
/* Rasterize a font glyph onto a 2D-mapped NNS_G2d character canvas by resolving each covered tile index. */
#include "psz_arm_tail_v1.h"

void NNS_G2dCharCanvasDrawGlyph2D(const At1G2dCanvas2D *canvas, void **font, int x, int y, u32 palette, const At1G2dFontGlyph *glyph)
{
    u32 canvas_w, canvas_h;
    int tile_bytes = (canvas->depth * 64) / 8;
    u32 glyph_w = glyph->metrics[1];
    const u8 *font_info = AT1_G2D_FONT_INFO(font);
    u32 glyph_h;
    u32 left, top, right, bottom, cols, rows;
    int sum_x, sum_y, cur_x, end_x, end_y;
    u32 tile_x, tile_y;
    At1G2dBlitInfo blit;
    u8 *pixels;
    u32 grid_h, grid_w, base_h, base_w;
    At1G2dCanvasLayout2D layout;

    canvas_w = canvas->width;
    canvas_h = canvas->height;
    glyph_h = font_info[1];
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
    right = AT1_U32(sum_x + 7) >> 3;
    if (right >= canvas_w)
        right = canvas_w;
    bottom = AT1_U32(sum_y + 7) >> 3;
    if (bottom >= canvas_h)
        bottom = canvas_h;
    cols = right - left;
    rows = bottom - top;
    if (AT1_INT(cols) < 0 || AT1_INT(rows) < 0)
        return;
    pixels = canvas->pixels;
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
    layout = canvas->layout;
    grid_w = canvas->width;
    grid_h = canvas->height;
    base_w = layout.base_w;
    base_h = layout.base_h;
    for (tile_y = top; y > end_y; y -= 8, tile_y++) {
        blit.y = y;
        for (tile_x = left, cur_x = x; cur_x > end_x; tile_x++, cur_x -= 8) {
            u32 tile_idx = NNSi_G2dCharCanvasCalcTile2D(tile_x, tile_y, grid_w, grid_h, base_w, base_h);
            blit.destination = AT1_U32_PTR(pixels + tile_idx * tile_bytes);
            blit.x = cur_x;
            NNSi_G2dCharCanvasBlitGlyph(&blit);
        }
    }
}
