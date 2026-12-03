// FUN_020d37a4 - readable. matched: src/arm9/FUN_020d37a4.c
/* Read an unsigned 16-bit big-endian integer from a byte buffer at the given offset. */
#include "psz_upper_v3.h"

u32 Gti2_ReadShortBE(const u8 *buf, u32 offset)
{
    u32 high_byte = buf[offset];
    offset++;
    return UPPER_TO_U16((high_byte << 8) & 0xff00u) | buf[offset];
}
