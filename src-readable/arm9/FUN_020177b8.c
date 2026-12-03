// FUN_020177b8 - readable. matched: src/arm9/FUN_020177b8.c
/* Fill all character tiles of a 4bpp or 8bpp 2D character canvas with a solid color index. */
#include <psz_sdk_arm_v3.h>

void NNS_G2dCharCanvasClear(NnsV3G2dCharCanvas *canvas, s32 color)
{
    u32 fill_word = NNS_V3_G2dMakeFillColor(canvas->bpp, color);
    s32 row;
    s32 tile_bytes = (canvas->bpp * 64) / 8;
    s32 row_stride = tile_bytes * canvas->pitch;
    s32 row_bytes = tile_bytes * canvas->area_width;
    u8 *dst = canvas->char_base;

    for (row = 0; row < canvas->area_height; row++) {
        NNS_V3_MI_FILL_FAST(fill_word, dst, row_bytes);
        dst += row_stride;
    }
}
