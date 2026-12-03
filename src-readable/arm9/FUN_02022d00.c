// FUN_02022d00 - readable. matched: src/arm9/FUN_02022d00.c
/* Check whether an ARP entry already exists for the next-hop IP of dst_ip. */
#include "psz_nns_arm_v3.h"

s32 CPSi_HasArpForRoute(u32 dst_ip)
{
    u32 next_hop = CPSi_ResolveNextHopIp(dst_ip);

    if (!next_hop)
        return 1;
    return CPSi_LookupArpCache(next_hop);
}
