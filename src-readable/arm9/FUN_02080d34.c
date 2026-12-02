// FUN_02080d34 - readable. matched: src/arm9/FUN_02080d34.c
/* Unpack a 1bpp canvas bitmap into byte-per-pixel format. */
#include <psz_status.h>

void CanvasBitmap_Unpack1Bpp(const u8 *src_bits, u8 *dst_bytes)
{
    CanvasBitmap_Expand1BppToBytes(src_bits, dst_bytes);
}
