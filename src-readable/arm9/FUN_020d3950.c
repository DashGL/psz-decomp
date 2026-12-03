// FUN_020d3950 - readable. matched: src/arm9/FUN_020d3950.c
/* Deliver a reliable payload if connected, or trigger unexpected-message handling otherwise. */
#include "psz_upper_v8.h"

s32 Gti2_DeliverReliableMessage(Gti2Connection *conn, const void *msg, s32 len)
{
    s32 cur_state = conn->state;
    if (cur_state != GTI2_STATE_CONNECTED && cur_state != GTI2_STATE_CLOSING) {
        if (Gti2_HandleUnexpectedMsg(conn) == 0)
            return 0;
    } else if (Gs_ArrayLength(conn->recv_filters)) {
        if (Gti2_FilterReceive(conn, 0, msg, len, 1))
            return 1;
        return 0;
    } else if (Gti2_ReceivedCallback(conn, msg, len, 1) == 0)
        return 0;
    return 1;
}
