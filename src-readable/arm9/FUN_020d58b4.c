// FUN_020d58b4 - readable. matched: src/arm9/FUN_020d58b4.c
/* Return the first non-loopback local IPv4 address for NATNeg, preferring public IPs. */
#include "psz_upper_v5.h"
#pragma opt_common_subs off

s32 NatNeg_GetLocalIp(void)
{
    s32 chosen_ip = 0;
    GsHostent *host_info = GsSocket_GetLocalHost();
    s32 addr_idx;
    if (!host_info)
        return 0;
    for (addr_idx = 0; ; addr_idx++) {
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
