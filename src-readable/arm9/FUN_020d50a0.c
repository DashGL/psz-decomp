// FUN_020d50a0 - readable. matched: src/arm9/FUN_020d50a0.c
/* Per-connection GT2 think callback that updates active connections and frees closed ones. */
#include "psz_upper_v5.h"

s32 Gti2_ConnectionThinkCallback(Gti2Connection **conn_ptr, const u32 *now_ptr)
{
    Gti2Connection *conn = *conn_ptr;
    u32 now_ms = *now_ptr;
    if (conn->state != GTI2_CONN_STATE_CLOSED && !Gti2_ConnectionThink(conn, now_ms))
        return 0;
    if (conn->state == GTI2_CONN_STATE_CLOSED && !conn->free_at_accept && !conn->callback_level)
        Gti2_FreeConnectionObject(conn);
    return 1;
}
