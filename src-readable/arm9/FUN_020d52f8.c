// FUN_020d52f8 - readable. matched: src/arm9/FUN_020d52f8.c
/* Return the first non-loopback local IPv4 address, preferring a public address. */
#include "psz_upper_v5.h"
#pragma opt_common_subs off

s32 Gti2_GetLocalIp(void)
{
    s32 chosen_ip = 0;
    GsHostent *host_info = GsSocket_GetLocalHost();
    if (!host_info)
        return chosen_ip;
    for (s32 addr_idx = 0; ; addr_idx++) {
        GsIpv4Addr *addr_entry = host_info->addr_list[addr_idx];
        if (!addr_entry)
            break;
        if (addr_entry->word != GTI2_LOOPBACK_IPV4) {
            chosen_ip = addr_entry->word;
            if (GsSocket_IsPublicIp(addr_entry))
                return chosen_ip;
        }
    }
    return chosen_ip;
}
