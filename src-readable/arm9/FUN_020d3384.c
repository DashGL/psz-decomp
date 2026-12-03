// FUN_020d3384 - readable. matched: src/arm9/FUN_020d3384.c
/* Send a GT2 keep-alive ping if more than 30 seconds elapsed since the last send. */
#include "psz_upper_v3.h"

s32 Gti2_CheckKeepAliveTimeout(Gti2Connection *conn, u32 now_ms)
{
    if (now_ms - conn->last_send_time > GTI2_KEEPALIVE_TIMEOUT_MS && !Gti2_SendPingPacket(conn))
        return 0;
    return 1;
}
