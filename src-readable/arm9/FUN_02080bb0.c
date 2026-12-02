// FUN_02080bb0 - readable. matched: src/arm9/FUN_02080bb0.c
/* Expand 768 bytes of 1bpp canvas data into 6144 one-byte-per-pixel values. */
#include <psz_status.h>

void CanvasBitmap_Expand1BppToBytes(const u8 *src_bits, u8 *dst_bytes)
{
    int byte_idx;
    int bit_idx;

    for (byte_idx = 0; byte_idx < CANVAS_PIXELS_BYTES; byte_idx++) {
        u32 packed = *src_bits++;

        for (bit_idx = 0; bit_idx < 8; bit_idx++)
            *dst_bytes++ = CanvasBitmap_BitToByte(g_CanvasBitMaskTableG[bit_idx], packed);
    }
}
