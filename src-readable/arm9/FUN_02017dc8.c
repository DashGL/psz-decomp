// FUN_02017dc8 - readable. matched: src/arm9/FUN_02017dc8.c
/* Populate a rectangular BG text area with sequential tile indices across 32x32 screen blocks. */
#include <psz_sdk_arm_v3.h>

void NNS_G2dCharCanvasMakeTextArea(u16 *dest, s32 width, s32 height, s32 x, s32 y, s32 stride, u32 tile, u32 palette)
{
    if (stride <= NNS_V3_G2D_SCREEN_TILE_SPAN) {
        NNSi_G2dCharCanvasMakeTextArea1D(dest + (stride * y + x), width, height, stride, tile, palette);
        return;
    }
    {
        s32 end_x = x + width;
        s32 end_y = y + height;
        s32 col_x;
        s32 row_y;
        u16 pal_bits = SDK_V3_U16(palette << NNS_V3_G2D_SCR_PALETTE_SHIFT);

        for (row_y = y; row_y < end_y; row_y++) {
            u16 *row_ptr = dest + ((row_y < NNS_V3_G2D_SCREEN_TILE_SPAN ? row_y : row_y + NNS_V3_G2D_SCREEN_TILE_SPAN) << 5);
            for (col_x = x; col_x < end_x; col_x++) {
                s32 col_off = col_x < NNS_V3_G2D_SCREEN_TILE_SPAN ? col_x : col_x + NNS_V3_G2D_SCREEN_BLOCK_STRIDE;
                row_ptr[col_off] = SDK_V3_U16(tile | pal_bits);
                tile++;
            }
        }
    }
}
