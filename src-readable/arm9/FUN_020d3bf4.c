// FUN_020d3bf4 - readable. matched: src/arm9/FUN_020d3bf4.c
/* Handle an incoming GT2 close message and notify the disconnect handler. */
#include "psz_upper_v5.h"

s32 Gti2_HandleCloseMessage(Gti2Connection *conn)
{
    s32 reason_code;
    if (!Gti2_SendEndpointLookup(conn))
        return 0;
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
