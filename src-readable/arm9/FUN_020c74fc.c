// FUN_020c74fc - readable. matched: src/arm9/FUN_020c74fc.c
/* Receive bytes from a connected DS socket and wrap any negative SOC error code. */
#include "psz_upper_v2.h"

s32 GsSocket_Recv(u32 sock, u32 buf, u32 len, u32 flags)
{
    return GsSocket_WrapError(Soc_Recv(sock, buf, len, flags), GS_SOCK_ERR_RET);
}
