// FUN_02025990 - readable. matched: src/arm9/FUN_02025990.c
/* Parse a dotted-quad IPv4 string into a host-order 32-bit address; returns 1 on success. */
#include "psz_nns_arm_v3.h"

s32 CPS_ParseIpv4String(const u8 *ip_str, u32 *out_ip)
{
    const u8 *stop_ptr;
    u32 ip_val = 0;
    s32 octet_idx;

    for (octet_idx = 0; octet_idx < 4; octet_idx++) {
        u32 octet = CPSi_ParseDecU32(ip_str, &stop_ptr);
        if (ip_str == stop_ptr)
            return 0;
        ip_str = stop_ptr;
        if (octet > 0xff || (octet_idx != 3 && *ip_str++ != '.') || (octet_idx == 3 && *ip_str))
            return 0;
        ip_val = (ip_val << 8) | octet;
    }
    *out_ip = ip_val;
    return 1;
}
