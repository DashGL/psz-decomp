// FUN_020d5d5c - readable. matched: src/arm9/FUN_020d5d5c.c
/* Resolve a NATNeg matchup server hostname, formatting the default domain name if NULL. */
#include "psz_upper_v3.h"

s32 NatNeg_ResolveMatchupServer(const char *hostname, s32 server_id)
{
    char host_buf[NATNEG_HOST_BUF_LEN];
    if (!hostname) {
        Upper_Snprintf(host_buf, NATNEG_HOST_BUF_LEN, g_NatNegHostFormat, g_NatNegDomainName, server_id);
        hostname = host_buf;
    }
    return NatNeg_ResolveHostIp(hostname);
}
