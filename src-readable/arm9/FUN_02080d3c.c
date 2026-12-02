// FUN_02080d3c - readable. matched: src/arm9/FUN_02080d3c.c
/* Pack a byte-per-pixel canvas image into 1bpp bitmap storage. */
#include <psz_status.h>

int CanvasBitmap_Pack1Bpp(u8 *dst_bits, const u8 *src_bytes)
{
    return CanvasBitmap_Pack1BppImpl(src_bytes, dst_bits);
}
