// FUN_02017bc8 - readable. matched: src/arm9/FUN_02017bc8.c
/* Populate the geometry, pixel format, and glyph-drawer fields of a 2D character canvas. */
#include <psz_sdk_arm_v2.h>

NnsV2G2dCharCanvas *NNSi_G2dCharCanvasInitCommon(NnsV2G2dCharCanvas *canvas, void *char_base, s32 area_w, s32 area_h, u32 dst_bpp, void *draw_fn, s32 tile_stride)
{
    canvas->area_width = area_w;
    canvas->area_height = area_h;
    canvas->dst_bpp = NNS_V2_U8(dst_bpp);
    canvas->char_base = char_base;
    canvas->draw_glyph_fn = draw_fn;
    canvas->stride = tile_stride;
    return canvas;
}
