// FUN_020d40dc - readable. matched: src/arm9/FUN_020d40dc.c
/* Handle a GT2 connection close/reject event unless the connection is already closed. */
#include "psz_upper_v5.h"

s32 Gti2_HandleRejectMessage(Gti2Connection *conn)
{
    s32 reason_code;
    if (conn->state == GTI2_CONN_STATE_CLOSED)
        return 1;
    switch (conn->state) {
    case GTI2_CONN_STATE_CLOSING:
        reason_code = 0;
        break;
    default:
        reason_code = 1;
        break;
    }
    if (!Gti2_SendAppMessage(conn, GTI2_APP_MSG_TYPE_DISCONNECT, reason_code))
        return 0;
    return 1;
}
