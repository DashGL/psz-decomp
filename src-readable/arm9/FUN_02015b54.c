// FUN_02015b54 - readable. matched: src/arm9/FUN_02015b54.c
/* Copy a rectangular 16-bit text or extended BG screen region row-by-row into screen RAM. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGCopyScreen16(u16 *dst_scr, NnsV2G2dScreenData16 *src_scn, s32 src_x, s32 src_y, s32 dst_x, s32 dst_y, s32 dst_width, s32 copy_w, s32 copy_h)
{
    u32 src_stride = src_scn->screen_width;
    u16 *src_base = src_scn->raw_data;
    s32 dst_ofs = dst_x + dst_y * dst_width;
    src_stride >>= NNS_G2D_TILE_PIXELS_SHIFT;
    {
        s32 src_ofs = src_x + src_y * NNS_V2_S32(src_stride);
        s32 row_bytes = copy_w << 1;
        s32 end_y = src_y + copy_h;
        u16 *src_row = src_base + src_ofs;
        u16 *dst_row = dst_scr + dst_ofs;
        for (; src_y < end_y; src_y++, src_row += src_stride, dst_row += dst_width)
            MI_CpuCopy16(src_row, dst_row, NNS_V2_U32(row_bytes));
    }
}
