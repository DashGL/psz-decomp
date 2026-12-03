// FUN_0202159c - readable. matched: src/arm9/FUN_0202159c.c
/* Return non-zero if ip_addr is an IPv4 multicast address (224.0.0.0/4). */
#include "psz_nns_arm_v3.h"

s32 CPSi_IsMulticastIp(u32 ip_addr)
{
    return (ip_addr & CPS_IPV4_MULTICAST_MASK) == CPS_IPV4_MULTICAST_PREFIX;
}
