// FUN_020d32b4 - readable. matched: src/arm9/FUN_020d32b4.c
/* Close a pending GT2 connection if its handshake exceeds the configured or 60s timeout. */
#include "psz_upper_v8.h"

s32 Gti2_CheckConnectionTimeout(Gti2Connection *conn, u32 now)
{
    if (conn->state < GTI2_STATE_CONNECTED) {
        s32 timed_out = 0;
        if (conn->initiated) {
            if (conn->timeout && now - conn->start_time > conn->timeout)
                timed_out = 1;
        } else if (conn->state < GTI2_STATE_AWAITING_REPLY && now - conn->start_time > GTI2_INCOMING_TIMEOUT_MS)
            timed_out = 1;
        if (timed_out) {
            Gti2_SendCloseMessage(conn);
            Gti2_MarkConnectionClosed(conn);
            if (Gti2_ConnectedCallback(conn, GTI2_CONNECT_RESULT_TIMED_OUT, 0, 0) == 0)
                return 0;
        }
    }
    return 1;
}
