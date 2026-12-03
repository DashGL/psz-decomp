// FUN_020214fc - readable. matched: src/arm9/FUN_020214fc.c
/* Return non-zero if ip_addr is broadcast, loopback, or belongs to the local subnet. */
#include "psz_nns_arm_v3.h"

s32 CPSi_IsLocalSubnetIp(u32 ip_addr)
{
    s32 is_local = 1;

    if (ip_addr != CPS_IPV4_BROADCAST && ip_addr != CPS_IPV4_LOOPBACK) {
        u32 mask = g_CpsStateDat.net_mask;
        if ((ip_addr & mask) != (g_CpsStateDat.my_ip & mask))
            is_local = 0;
    }
    return is_local;
}
