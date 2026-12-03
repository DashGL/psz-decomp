// FUN_02017180 - readable. matched: src/arm9/FUN_02017180.c
/* Blit a clipped glyph sub-rectangle from a packed bitstream into an 8x8 4bpp or 8bpp character tile. */
#include "psz_arm_tail_v1.h"

void NNSi_G2dCharCanvasBlitGlyph(At1G2dBlitInfo *blit)
{
    int pos_x = blit->x;
    int pos_y = blit->y;
    u32 left = AT1_U32(pos_x >= 0 ? pos_x : 0);
    int top = pos_y >= 0 ? pos_y : 0;
    u32 right = AT1_U32((pos_x + blit->width < 8) ? (pos_x + blit->width) : 8);
    int bottom = (pos_y + blit->height < 8) ? (pos_y + blit->height) : 8;
    u32 out_depth, in_bits, bit_offset;
    const u8 *src_base;
    u32 stride_bits, bit_pos;
    int src_y = -(pos_y > 0 ? 0 : pos_y);
    int src_x = -(pos_x > 0 ? 0 : pos_x);

    in_bits = blit->input_bits;
    stride_bits = blit->stride_bits;
    bit_offset = AT1_U32(src_y) * stride_bits + in_bits * AT1_U32(src_x);
    out_depth = blit->output_bits;
    left *= out_depth;
    right *= out_depth;
    src_base = blit->source;
    if (out_depth == 4) {
        u32 pal_base = blit->palette;
        u32 *row = blit->destination + top;
        u32 *end = blit->destination + bottom;
        for (; row < end; row++, bit_offset += stride_bits) {
            At1G2dBitReader reader;
            u32 row_bits = *row;

            reader.cursor = src_base + (bit_offset >> 3);
            reader.available = 0;
            reader.cur_byte = 0;
            NNSi_G2dBitReaderRead(&reader, AT1_INT(bit_offset) % 8);
            for (bit_pos = left; bit_pos < right; bit_pos += 4) {
                u32 pixel = NNSi_G2dBitReaderRead(&reader, in_bits);
                if (pixel)
                    row_bits = (row_bits & ~(0xfu << bit_pos)) | ((pal_base + pixel) << bit_pos);
            }
            *row = row_bits;
        }
    } else {
        u32 pal_base = blit->palette;
        At1G2dPixelPair *row = AT1_G2D_PIXEL_PAIR_PTR(blit->destination) + top;
        At1G2dPixelPair *end = AT1_G2D_PIXEL_PAIR_PTR(blit->destination) + bottom;
        for (; row < end; row++, bit_offset += stride_bits) {
            At1G2dBitReader reader;
            u32 lo = row->lo;
            u32 hi = row->hi;

            reader.cursor = src_base + (bit_offset >> 3);
            reader.available = 0;
            reader.cur_byte = 0;
            NNSi_G2dBitReaderRead(&reader, AT1_INT(bit_offset) % 8);
            for (bit_pos = left; bit_pos < right; bit_pos += 8) {
                u32 pixel = NNSi_G2dBitReaderRead(&reader, in_bits);
                if (pixel) {
                    if (bit_pos < 32)
                        lo = ((pal_base + pixel) << bit_pos) | (lo & ~(0xffu << bit_pos));
                    else {
                        u32 shift = bit_pos - 32;
                        hi = ((pal_base + pixel) << shift) | (hi & ~(0xffu << shift));
                    }
                }
            }
            row->lo = lo;
            row->hi = hi;
        }
    }
}
