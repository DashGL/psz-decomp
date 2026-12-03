// FUN_020c7498 - readable. matched: src/arm9/FUN_020c7498.c
/* Bind a DS socket to a local address (no-op returning 0 when port is 0). */
#include "psz_upper_v2.h"

s32 GsSocket_Bind(s32 sock, GsSockAddrRaw *addr, u8 addr_len)
{
    GsSockAddrRaw local_addr;
    if (!UPPER2_SOCKADDR_PORT(addr))
        return 0;
    local_addr = *addr;
    local_addr.bytes[0] = addr_len;
    return GsSocket_WrapError(Soc_Bind(sock, &local_addr), GS_SOCK_ERR_RET);
}
