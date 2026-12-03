// FUN_020dc5c8 - readable. matched: src/arm9/FUN_020dc5c8.c
/* Read a 32-bit little-endian integer from four unaligned bytes via big-endian pack and byte-swap. */
#include "psz_upper_v8.h"

u32 DwcBm_ReadLeU32(const u8 *src)
{
    u32 packed = 0;
    packed |= UPPER8_TO_U32(src[0]) << 24;
    packed |= UPPER8_TO_U32(src[1]) << 16;
    packed |= UPPER8_TO_U32(src[2]) << 8;
    packed |= UPPER8_TO_U32(src[3]);
    return UPPER8_BSWAP32_U32(packed);
}
