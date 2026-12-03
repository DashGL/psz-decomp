// FUN_020c7530 - readable. matched: src/arm9/FUN_020c7530.c
/* Send bytes on a connected DS socket and wrap any negative SOC error code. */
#include "psz_upper_v2.h"

s32 GsSocket_Send(u32 sock, u32 buf, u32 len, u32 flags)
{
    return GsSocket_WrapError(Soc_Send(sock, buf, len, flags), GS_SOCK_ERR_RET);
}
