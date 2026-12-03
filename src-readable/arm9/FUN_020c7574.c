// FUN_020c7574 - readable. matched: src/arm9/FUN_020c7574.c
/* Query the local bound address of a DS socket via SOC_GetSockName. */
#include "psz_upper_v2.h"

s32 GsSocket_GetSockName(u32 sock, u8 *addr, u32 *addr_len)
{
    s32 status;
    addr[0] = UPPER2_TO_U8(*addr_len);
    status = Soc_GetSockName(sock, addr);
    *addr_len = addr[0];
    return GsSocket_WrapError(status, GS_SOCK_ERR_RET);
}
