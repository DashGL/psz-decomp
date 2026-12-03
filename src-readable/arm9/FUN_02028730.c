// FUN_02028730 - readable. matched: src/arm9/FUN_02028730.c
/* Split a 32-bit word into four bytes in big-endian order. */
#include <psz_nns_arm_v2.h>

void SOC_U32to4U8(u32 word, u8 *out_bytes)
{
    out_bytes[0] = word >> 24;
    out_bytes[1] = word >> 16;
    out_bytes[2] = word >> 8;
    out_bytes[3] = word;
}
