// FUN_020c7468 - readable. matched: src/arm9/FUN_020c7468.c
/* Create a DS socket and wrap any negative SOC error code. */
#include "psz_upper_v2.h"

s32 GsSocket_Create(s32 af, s32 type, s32 protocol)
{
    return GsSocket_WrapError(Soc_Socket(af, type), GS_SOCK_ERR_RET);
}
