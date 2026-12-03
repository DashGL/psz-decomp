// FUN_020d3fb0 - readable. matched: src/arm9/FUN_020d3fb0.c
/* Validate a 2-byte GT2 ping response payload and dispatch the ping callback. */
#include "psz_upper_v5.h"

s32 Gti2_HandlePingResponse(Gti2Connection *conn, const void *payload, s32 length)
{
    if (length != 2) {
        if (Gti2_HandleUnrecognizedMsg(conn))
            return 1;
        return 0;
    }
    if (Gti2_SendPingCallback(conn, Gti2_ReadShortBE(payload, 0)))
        return 1;
    return 0;
}
