// FUN_020d67f4 - readable. matched: src/arm9/FUN_020d67f4.c
/* Resolve a host string and port into a QR2 socket address, falling back to DNS lookup when needed. */
#include "psz_upper_v9.h"

s32 Qr2_ResolveAddr(const char *host_str, s32 port, NatNegSockAddr *addr_out, Qr2Hostent **host_out)
{
    u16 port16 = UPPER9_TO_U16(port);
    Qr2Hostent *host = 0;
    addr_out->family = QR2_AF_INET;
    addr_out->port = UPPER9_BSWAP16(port16);
    if (!host_str)
        addr_out->ip = 0;
    else
        addr_out->ip = Gs_InetAddr(host_str);
    if (addr_out->ip == UPPER9_TO_U32(QR2_INADDR_NONE)) {
        if (Upper9_StrCmp(host_str, g_Qr2BroadcastIpStr)) {
            host = Upper9_GetHostByName(host_str);
            if (!host)
                return 0;
            addr_out->ip = **host->addr_list;
        }
    }
    if (host_out)
        *host_out = host;
    return 1;
}
