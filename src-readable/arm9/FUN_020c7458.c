// FUN_020c7458 - readable. matched: src/arm9/FUN_020c7458.c
/* Record negative socket error codes in global state and return fallback on error. */
#include "psz_upper_v2.h"

s32 GsSocket_WrapError(s32 status, s32 fallback)
{
    if (status < 0) {
        g_GsGlobalAlloc.last_socket_error = status;
        return fallback;
    }
    return status;
}
