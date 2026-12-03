// FUN_02017048 - readable. matched: src/arm9/FUN_02017048.c
/* Fill a sub-rectangle within a single 8x8 4bpp or 8bpp character tile with a packed pixel color. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dCharCanvasClearChar(void *tile_dst, u32 start_x, u32 start_y, u32 rect_w, u32 rect_h, u32 fill_color, u32 bpp)
{
    if (rect_w == 8 && rect_h == 8) {
        NNS_V4_MI_FILL_FAST_U32(fill_color, tile_dst, bpp << 3);
        return;
    }
    if (bpp == 4) {
        u32 row_mask, bit_shift, tail_bits, masked_col;
        u32 *row_ptr, *row_end;

        bit_shift = start_x * 4;
        tail_bits = 32 - (bit_shift + rect_w * 4);
        row_mask = ((~0u >> bit_shift) << (tail_bits + start_x * 4)) >> tail_bits;
        row_ptr = SDK_V4_U32_PTR(tile_dst) + start_y;
        row_end = row_ptr + rect_h;
        masked_col = fill_color & row_mask;
        row_mask = ~row_mask;
        while (row_ptr < row_end) {
            *row_ptr = masked_col | (*row_ptr & row_mask);
            row_ptr++;
        }
    } else {
        u32 mask_lo, mask_hi, tail_bits, col_lo, col_hi;
        NnsV4G2dTilePair *row_ptr, *row_end;

        start_x *= 8;
        mask_lo = ~0u;
        tail_bits = 64 - (start_x + rect_w * 8);
        mask_lo >>= start_x;
        if (tail_bits < 32)
            mask_lo <<= start_x;
        else {
            u32 extra = tail_bits - 32;
            mask_lo = (mask_lo << (start_x + extra)) >> extra;
        }
        mask_hi = ~0u << tail_bits;
        if (start_x < 32)
            mask_hi >>= tail_bits;
        else {
            u32 extra = start_x - 32;
            mask_hi = (mask_hi >> (extra + tail_bits)) << extra;
        }
        row_ptr = (NnsV4G2dTilePair *)tile_dst + start_y;
        row_end = row_ptr + rect_h;
        col_lo = fill_color & mask_lo;
        col_hi = fill_color & mask_hi;
        mask_lo = ~mask_lo;
        mask_hi = ~mask_hi;
        while (row_ptr < row_end) {
            row_ptr->lo = col_lo | (row_ptr->lo & mask_lo);
            row_ptr->hi = col_hi | (row_ptr->hi & mask_hi);
            row_ptr++;
        }
    }
}
