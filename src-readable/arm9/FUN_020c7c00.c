// FUN_020c7c00 - readable. matched: src/arm9/FUN_020c7c00.c
/* Resolve a host string and port into an IPv4 sockaddr_in via inet_addr or gethostbyname. */
#include "psz_upper_v2.h"

s32 GsSocket_ResolveAddr(const char *host_name, s32 host_port, GsSockAddrIn *out_addr)
{
    u16 port16 = host_port;
    s32 resolved_ip;
    out_addr->family = GS_SOCK_AF_INET;
    out_addr->port = UPPER2_SWAP16(port16);
    resolved_ip = GsSocket_InetAddr(host_name);
    out_addr->ip = resolved_ip;
    if (resolved_ip == GS_SOCK_ERR_RET) {
        char *host_ent = Soc_GetHostByName(host_name);
        if (!host_ent)
            return 0;
        out_addr->ip = UPPER2_HOSTENT_FIRST_IP(host_ent);
    }
    return 1;
}
