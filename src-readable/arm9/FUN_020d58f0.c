// FUN_020d58f0 - readable. matched: src/arm9/FUN_020d58f0.c
/* Query the bound UDP port of a NATNeg socket, returning 0 on error. */
#include "psz_upper_v5.h"

u16 NatNeg_GetSocketPort(s32 sock)
{
    GsSockAddrIn sock_addr;
    s32 addr_len = NATNEG_SOCKADDR_LEN;
    if (GsSocket_GetSockName(sock, &sock_addr, &addr_len) == NATNEG_SOCK_ERROR)
        return 0;
    return sock_addr.port;
}
