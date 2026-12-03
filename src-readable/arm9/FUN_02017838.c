// FUN_02017838 - readable. matched: src/arm9/FUN_02017838.c
/* Fill a rectangular pixel area on an NNSG2dCharCanvas tile by tile using NNSi_G2dCharCanvasClearChar. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dCharCanvasClearArea(const NnsV4G2dCharCanvasFull *canvas, s32 color_idx,
                                s32 rect_x, s32 rect_y, s32 rect_w, s32 rect_h)
{
    s32 tile_x, tile_y, local_x, local_y, sub_w, sub_h;
    s32 x_limit, y_limit, tile_x_end; u8 *tile_ptr;
    s32 tile_y_end; u8 *row_base; s32 tile_x_start, tile_bytes, row_stride;
    u8 bpp_val;
    u32 packed_color;

    x_limit = rect_x + rect_w;
    y_limit = rect_y + rect_h;
    bpp_val = canvas->dst_bpp;
    packed_color = NNSi_V4G2dMakeTileColor(bpp_val, color_idx);

    tile_x_start = rect_x & ~7;
    tile_y = rect_y & ~7;
    tile_x_end = (x_limit + 7) & ~7;
    tile_y_end = (y_limit + 7) & ~7;
    tile_bytes = (bpp_val * 64) / 8;
    row_base = canvas->char_base + tile_bytes * ((tile_y / 8) * canvas->stride_param + (tile_x_start / 8));
    row_stride = canvas->stride_param * tile_bytes;
    for (; tile_y < tile_y_end; tile_y += 8) {
        local_y = (tile_y < rect_y) ? (rect_y - tile_y) : 0;
        sub_h = ((y_limit - tile_y > 8) ? 8 : (y_limit - tile_y)) - local_y;
        tile_ptr = row_base;
        for (tile_x = tile_x_start; tile_x < tile_x_end; tile_x += 8) {
            local_x = (tile_x < rect_x) ? (rect_x - tile_x) : 0;
            sub_w = ((x_limit - tile_x > 8) ? 8 : (x_limit - tile_x)) - local_x;
            NNS_V4_G2dCharCanvasClearCharS32(tile_ptr, local_x, local_y, sub_w, sub_h, packed_color, bpp_val);
            tile_ptr += tile_bytes;
        }
        row_base += row_stride;
    }
}
