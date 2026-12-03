// FUN_020229a0 - readable. matched: src/arm9/FUN_020229a0.c
/* Return non-zero if both IPv4 addresses are neither 0.0.0.0 nor 255.255.255.255. */
#include "psz_nns_arm_v3.h"

s32 CPSi_IsValidIpPair(u32 ip_a, u32 ip_b)
{
    return ip_a != CPS_IPV4_ANY && ip_a != CPS_IPV4_BROADCAST &&
           ip_b != CPS_IPV4_ANY && ip_b != CPS_IPV4_BROADCAST;
}
