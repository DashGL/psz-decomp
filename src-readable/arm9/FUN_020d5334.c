// FUN_020d5334 - readable. matched: src/arm9/FUN_020d5334.c
/* Query the bound UDP port of a GT2 socket, returning 0 on error. */
#include "psz_upper_v5.h"

u16 Gti2_GetSocketPort(s32 sock)
{
    GsSockAddrIn sock_addr;
    s32 addr_len = GTI2_SOCKADDR_LEN;
    if (GsSocket_GetSockName(sock, &sock_addr, &addr_len) == -1)
        return 0;
    return sock_addr.port;
}
