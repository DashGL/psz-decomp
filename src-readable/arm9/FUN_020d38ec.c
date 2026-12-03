// FUN_020d38ec - readable. matched: src/arm9/FUN_020d38ec.c
/* Deliver an unreliable payload to receive filters or the GT2 connection's receive callback. */
#include "psz_upper_v8.h"

s32 Gti2_DeliverUnreliableMessage(Gti2Connection *conn, const void *msg, s32 len)
{
    if (conn->state != GTI2_STATE_CONNECTED && conn->state != GTI2_STATE_CLOSING)
        return 1;
    if (Gs_ArrayLength(conn->recv_filters)) {
        if (Gti2_FilterReceive(conn, 0, msg, len, 0))
            return 1;
        return 0;
    } else {
        if (Gti2_ReceivedCallback(conn, msg, len, 0))
            return 1;
        return 0;
    }
}
