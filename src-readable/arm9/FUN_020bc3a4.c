// FUN_020bc3a4 - readable. matched: src/arm9/FUN_020bc3a4.c
/* Read the 24-bit little-endian uncompressed size from a DS LZ77 header. */
#include <psz_core.h>

u32 LZ77_GetUncompressedSize(const u8 *lz_hdr)
{
    u32 size = 0;

    if (lz_hdr)
        size = (lz_hdr[3] << 16) | (lz_hdr[1] | (lz_hdr[2] << 8));
    return size;
}
