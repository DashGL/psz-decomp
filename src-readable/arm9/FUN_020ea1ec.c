// FUN_020ea1ec - readable. matched: src/arm9/FUN_020ea1ec.c
/* Return 1 if the first IPv4 octet is a valid non-loopback unicast class A-C address. */
#include "psz_upper_v4.h"

s32 DwcNet_IsValidUnicastOctet(const u8 *ipv4_addr)
{
    u32 first_octet = *ipv4_addr;
    if (first_octet == DWC_NET_LOOPBACK_OCTET)
        return 0;
    if (first_octet < DWC_NET_UNICAST_MIN_OCTET)
        return 0;
    if (first_octet <= DWC_NET_UNICAST_MAX_OCTET)
        return 1;
    return 0;
}
