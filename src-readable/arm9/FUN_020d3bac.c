// FUN_020d3bac - readable. matched: src/arm9/FUN_020d3bac.c
/* Process a server reject message, closing the connection and notifying the connected callback. */
#include "psz_upper_v8.h"

s32 Gti2_HandleReject(Gti2Connection *conn, const void *reason_msg, s32 reason_len)
{
    if (conn->state != GTI2_STATE_AWAITING_ACCEPT) {
        if (Gti2_HandleUnexpectedMsg(conn))
            return 1;
        return 0;
    }
    Gti2_MarkConnectionClosed(conn);
    if (Gti2_SendCloseMessage(conn) == 0)
        return 0;
    if (Gti2_ConnectedCallback(conn, GTI2_CONNECT_RESULT_REJECTED, reason_msg, reason_len))
        return 1;
    return 0;
}
