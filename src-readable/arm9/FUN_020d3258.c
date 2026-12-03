// FUN_020d3258 - readable. matched: src/arm9/FUN_020d3258.c
/* Reject an incoming GT2 connection with an optional message and mark it closing. */
#include "psz_upper_v5.h"

void Gti2_RejectConnection(Gti2Connection *conn, const char *message, s32 length, ...)
{
    conn->free_at_accept = 0;
    if (conn->state == GTI2_CONN_STATE_AWAITING_REPLY) {
        Gti2_NormalizeMessageArgs(&message, &length);
        Gti2_SendRejectPacket(conn, message, length);
        conn->state = GTI2_CONN_STATE_CLOSING;
    }
}
