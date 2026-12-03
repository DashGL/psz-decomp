// FUN_020d37d0 - readable. matched: src/arm9/FUN_020d37d0.c
/* Mark a GT2 connection closed and invoke the appropriate connected or closed callback. */
#include "psz_upper_v8.h"

s32 Gti2_ConnectionCleanup(Gti2Connection *conn, s32 connect_result, s32 close_reason)
{
    s32 cur_state = conn->state;
    if (cur_state < GTI2_STATE_CONNECTED) {
        if (conn->initiated) {
            Gti2_MarkConnectionClosed(conn);
            if (Gti2_ConnectedCallback(conn, connect_result, 0, 0) == 0)
                return 0;
        } else {
            if (cur_state == GTI2_STATE_AWAITING_REPLY)
                conn->free_at_accept = 1;
            Gti2_MarkConnectionClosed(conn);
        }
    } else if (cur_state != GTI2_STATE_CLOSED) {
        Gti2_MarkConnectionClosed(conn);
        if (Gti2_ClosedCallback(conn, UPPER8_AS_VOID_PTR(close_reason)) == 0)
            return 0;
    }
    return 1;
}
