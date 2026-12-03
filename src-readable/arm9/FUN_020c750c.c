// FUN_020c750c - readable. matched: src/arm9/FUN_020c750c.c
/* Receive a datagram from a DS socket, adapting the sockaddr length field for SOC_RecvFrom. */
#include "psz_upper_v2.h"

s32 GsSocket_RecvFrom(u32 sock, void *buf, u32 len, u32 flags, u8 *addr, u32 *addr_len)
{
    s32 status;
    addr[0] = UPPER2_TO_U8(*addr_len);
    status = Soc_RecvFrom(sock, buf, len, flags, addr);
    *addr_len = addr[0];
    return GsSocket_WrapError(status, GS_SOCK_ERR_RET);
}
