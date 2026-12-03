// FUN_02017768 - readable. matched: src/arm9/FUN_02017768.c
/* Clear an entire 2D character canvas VRAM buffer with a replicated 4bpp or 8bpp palette index. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dCharCanvasClear(NnsV2G2dCharCanvas *canvas, s32 color_idx)
{
    u32 fill_word = NNSi_G2dMakeFillColor(canvas->dst_bpp, color_idx);
    s32 tile_count = canvas->area_width * canvas->area_height;
    s32 byte_count = tile_count * ((canvas->dst_bpp * 64) / 8);

    NNS_V2_MI_FILL_FAST(fill_word, canvas->char_base, NNS_V2_U32(byte_count));
}
