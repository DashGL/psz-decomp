// FUN_020c74d0 - readable. matched: src/arm9/FUN_020c74d0.c
/* Connect a DS socket to a remote address after filling in the SOC address length byte. */
#include "psz_upper_v2.h"

s32 GsSocket_Connect(void *sock, GsSockAddrRaw *addr, u8 addr_len)
{
    GsSockAddrRaw local_addr = *addr;
    local_addr.bytes[0] = addr_len;
    return GsSocket_WrapError(Soc_Connect(sock, &local_addr), GS_SOCK_ERR_RET);
}
