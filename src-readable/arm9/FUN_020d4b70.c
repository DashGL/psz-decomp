// FUN_020d4b70 - readable. matched: src/arm9/FUN_020d4b70.c
/* Dispatch a GT2 datagram send to either the reliable or unreliable packet path. */
#include "psz_upper_v3.h"

s32 Gti2_DispatchDatagramSend(void *conn, const void *buf, s32 len, s32 use_primary)
{
    if (use_primary)
        return Gti2_SendDatagramA(conn, buf, len);
    return Gti2_SendDatagramB(conn, buf, len);
}
