// FUN_02080be4 - readable. matched: src/arm9/FUN_02080be4.c
/* Expand 768 bytes of 1bpp canvas data into 1536 bytes of 2bpp pixel data. */
#include <psz_status.h>

void CanvasBitmap_Expand1BppTo2Bpp(const u8 *src_bits, u8 *dst_2bpp)
{
    int byte_idx;
    int bit_idx;

    for (byte_idx = 0; byte_idx < CANVAS_PIXELS_BYTES; byte_idx++) {
        u8 packed = *src_bits;

        src_bits++;
        bit_idx = 0;
        do {
            u8 out_byte = 0;

            if (packed & g_CanvasBitMaskTable[bit_idx])
                out_byte |= 1;
            if (packed & g_CanvasBitMaskTable[bit_idx + 1])
                out_byte |= 4;
            if (packed & g_CanvasBitMaskTable[bit_idx + 2])
                out_byte |= 16;
            if (packed & g_CanvasBitMaskTable[bit_idx + 3])
                out_byte |= 64;
            *dst_2bpp++ = out_byte;
            bit_idx += 4;
        } while (bit_idx < 8);
    }
}
