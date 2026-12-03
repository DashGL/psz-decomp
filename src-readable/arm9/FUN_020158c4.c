// FUN_020158c4 - readable. matched: src/arm9/FUN_020158c4.c
/* Copy a rectangular region of 16-bit BG screen tiles between 32x32-blocked DS screen buffers. */
#include <psz_sdk_arm_v3.h>

void NNSi_G2dBGCopyScreen2D(u16 *dest, u16 *source, s32 src_x, s32 src_y, s32 dst_x, s32 dst_y, s32 dst_w, s32 dst_h, s32 width, s32 height)
{
    s32 end_y = src_y + height;
    s32 end_x = src_x + width;
    s32 src_w = SDK_V3_U32(source[0]) >> NNS_V3_G2D_TILE_PIXELS_SHIFT;
    s32 src_h = SDK_V3_U32(source[1]) >> NNS_V3_G2D_TILE_PIXELS_SHIFT;
    u16 *src_tiles = source + 6;
    s32 cur_y;
    s32 cur_x;
    s32 out_x;
    s32 out_y = dst_y;

    for (cur_y = src_y; cur_y < end_y; cur_y++, out_y++) {
        for (cur_x = src_x, out_x = dst_x; cur_x < end_x; cur_x++, out_x++) {
            u16 *src_ptr = NNS_V3_G2dScreenTilePtr(src_tiles, cur_x, cur_y, src_w, src_h);
            u16 *dst_ptr = NNS_V3_G2dScreenTilePtr(dest, out_x, out_y, dst_w, dst_h);
            *dst_ptr = *src_ptr;
        }
    }
}
