// FUN_0202153c - readable. matched: src/arm9/FUN_0202153c.c
/* Resolve the next-hop IPv4 address: return ip_addr if local, otherwise the gateway IP. */
#include "psz_nns_arm_v3.h"

u32 CPSi_ResolveNextHopIp(u32 ip_addr)
{
    if (!CPSi_IsLocalSubnetIp(ip_addr))
        ip_addr = g_CpsStateDat.gateway_ip;
    return ip_addr;
}
