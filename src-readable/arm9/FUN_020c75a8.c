// FUN_020c75a8 - readable. matched: src/arm9/FUN_020c75a8.c
/* Return the last recorded GameSpy socket error code from global state. */
#include "psz_upper_v1.h"

s32 GsSocket_GetLastError(s32 sock_handle)
{
    return g_GsSocketState[1];
}
