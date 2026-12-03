// FUN_020d37bc - readable. matched: src/arm9/FUN_020d37bc.c
/* Write a 16-bit integer in big-endian byte order into a GT2 packet buffer. */
#include "psz_upper_v1.h"

void Gti2_WriteShortBE(u8 *buf, s32 offset, s32 value)
{
    buf[offset++] = value >> 8;
    buf[offset] = value;
}
