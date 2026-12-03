// FUN_020c7478 - readable. matched: src/arm9/FUN_020c7478.c
/* Close a DS socket and wrap any negative SOC error code. */
#include "psz_upper_v2.h"

s32 GsSocket_Close(u32 sock)
{
    return GsSocket_WrapError(Soc_Close(sock), GS_SOCK_ERR_RET);
}
