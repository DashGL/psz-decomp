// FUN_020d947c - readable. matched: src/arm9/FUN_020d947c.c
/* Append a 32-bit IP word to a ServerBrowsing master buffer after host/network byte-order conversion. */
#include "psz_upper_v8.h"

void Sb_WriteIpBe(void *out_buf, u32 ip_word, u32 *byte_count)
{
    u32 swapped = UPPER8_BSWAP32_U32(ip_word);
    u32 normalized = 0;
    normalized |= (swapped & 0x000000ffu) << 24;
    normalized |= (swapped & 0x0000ff00u) << 8;
    normalized |= (swapped & 0x00ff0000u) >> 8;
    normalized |= (swapped & 0xff000000u) >> 24;
    Sb_AppendU32(out_buf, normalized, byte_count);
}
