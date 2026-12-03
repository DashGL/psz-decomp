// FUN_02025a90 - readable. matched: src/arm9/FUN_02025a90.c
/* Resolve a host via cache or up to 3 retry rounds across primary and secondary DNS servers. */
#define FA_SELF_02025A90
#include "psz_arm9_final_a.h"

int FaCps_ResolveHostWithRetry(void *host_name)
{
    int resolved_ip;
    unsigned short src_ports[2];
    unsigned char server_active[2];

    src_ports[0] = FaCps_NextRandPort();
    src_ports[1] = FaCps_NextRandPort();
    if (FaCps_DnsCheckCache(host_name, &resolved_ip))
        return resolved_ip;
    server_active[0] = 1;
    server_active[1] = 1;
    FaCps_ProbeDnsServers(host_name, src_ports, server_active, &resolved_ip);
    if (resolved_ip == -1)
        resolved_ip = 0;
    return resolved_ip;
}
