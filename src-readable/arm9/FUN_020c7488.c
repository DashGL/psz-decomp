// FUN_020c7488 - readable. matched: src/arm9/FUN_020c7488.c
/* Shut down a DS socket and wrap any negative SOC error code. */
#include "psz_upper_v2.h"

s32 GsSocket_Shutdown(u32 sock, s32 how)
{
    return GsSocket_WrapError(Soc_Shutdown(sock), GS_SOCK_ERR_RET);
}
