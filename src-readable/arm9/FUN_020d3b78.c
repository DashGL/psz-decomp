// FUN_020d3b78 - readable. matched: src/arm9/FUN_020d3b78.c
/* Handle an incoming GT2 accept message and transition to connected when expected. */
#include "psz_upper_v5.h"

s32 Gti2_HandleAcceptMessage(Gti2Connection *conn)
{
    if (conn->state != GTI2_CONN_STATE_AWAITING_ACCEPT) {
        if (Gti2_HandleUnrecognizedMsg(conn))
            return 1;
        return 0;
    }
    conn->state = GTI2_CONN_STATE_CONNECTED;
    if (Gti2_SendConnectedCallback(conn, 0, 0, 0))
        return 1;
    return 0;
}
