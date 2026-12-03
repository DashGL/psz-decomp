// FUN_020d3288 - readable. matched: src/arm9/FUN_020d3288.c
/* Send raw payload bytes over a GT2 connection and refresh its last-send timestamp. */
#include "psz_upper_v5.h"

s32 Gti2_ConnectionSendData(Gti2Connection *conn, const void *data, s32 length)
{
    if (!Gti2_SocketSendRaw(conn->socket, conn->ip, conn->port, data, length))
        return 0;
    conn->last_send_time = GsTime_CurrentMs();
    return 1;
}
