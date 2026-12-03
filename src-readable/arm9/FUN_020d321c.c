// FUN_020d321c - readable. matched: src/arm9/FUN_020d321c.c
/* Accept an incoming GT2 connection, send the accept packet, and install callbacks. */
#include "psz_upper_v5.h"

s32 Gti2_AcceptConnection(Gti2Connection *conn, const Gti2Callbacks *callbacks)
{
    if (conn->free_at_accept) {
        conn->free_at_accept = 0;
        return 0;
    }
    conn->free_at_accept = 0;
    if (conn->state != GTI2_CONN_STATE_AWAITING_REPLY)
        return 0;
    Gti2_SendAcceptPacket(conn);
    conn->state = GTI2_CONN_STATE_CONNECTED;
    if (callbacks)
        conn->callbacks = *callbacks;
    return 1;
}
