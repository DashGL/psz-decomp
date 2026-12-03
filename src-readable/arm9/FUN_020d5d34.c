// FUN_020d5d34 - readable. matched: src/arm9/FUN_020d5d34.c
/* Resolve a dotted IPv4 address or hostname to a 32-bit IPv4 address. */
#include "psz_upper_v5.h"

s32 NatNeg_ResolveHostIp(const char *hostname)
{
    s32 ip_addr = GsSocket_InetAddr(hostname);
    if (ip_addr == NATNEG_SOCK_ERROR) {
        GsHostent *host_info = Upper5_GetHostByName(hostname);
        if (!host_info)
            return 0;
        ip_addr = host_info->addr_list[0]->word;
    }
    return ip_addr;
}
