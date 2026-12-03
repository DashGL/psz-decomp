// FUN_02021560 - readable. matched: src/arm9/FUN_02021560.c
/* Return non-zero if ip_addr is the local-subnet directed broadcast address. */
#include "psz_nns_arm_v3.h"

s32 CPSi_IsSubnetBroadcastIp(u32 ip_addr)
{
    u32 host_mask;
    s32 is_broadcast = 0;

    if (CPSi_IsLocalSubnetIp(ip_addr)) {
        host_mask = ~g_CpsStateDat.net_mask;
        if ((ip_addr & host_mask) == host_mask)
            is_broadcast = 1;
    }
    return is_broadcast;
}
