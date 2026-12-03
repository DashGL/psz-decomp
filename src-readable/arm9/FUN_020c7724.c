// FUN_020c7724 - readable. matched: src/arm9/FUN_020c7724.c
/* Test whether a network-order IPv4 address falls within RFC 1918 private ranges. */
#include "psz_upper_v7.h"

s32 GsSocket_IsPrivateIp(const u32 *net_ip_ptr)
{
    u32 raw_ip = *net_ip_ptr;
    u32 host_ip = UPPER7_BYTESWAP32(raw_ip);
    s32 octet_a = UPPER7_TO_U8(host_ip >> 24);
    s32 octet_b = UPPER7_TO_U8(host_ip >> 16);
    if (octet_a == 10)
        return 1;
    if (octet_a == 172 && octet_b >= 16 && octet_b <= 31)
        return 1;
    if (octet_a == 192 && octet_b == 168)
        return 1;
    return 0;
}
