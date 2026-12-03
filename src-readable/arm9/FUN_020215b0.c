// FUN_020215b0 - readable. matched: src/arm9/FUN_020215b0.c
/* Return non-zero if an incoming packet's destination IPv4 address is accepted by this host. */
#include "psz_nns_arm_v3.h"

s32 CPSi_IsAcceptedDestIp(u32 ip_addr)
{
    return (g_CpsStateDat.my_ip == 0 || ip_addr == g_CpsStateDat.my_ip) ||
           ip_addr == CPS_IPV4_LOOPBACK ||
           CPSi_IsSubnetBroadcastIp(ip_addr) ||
           CPSi_IsMulticastIp(ip_addr);
}
