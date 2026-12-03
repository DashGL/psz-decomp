// FUN_020d2f8c - readable. matched: src/arm9/FUN_020d2f8c.c
/* Invoke a GT2 connection's receive-filter callback at filter_id and finalize deferred socket teardown. */
#include "psz_upper_v9.h"

s32 Gti2_RecvFilterCallback(Gti2Connection *conn, s32 filter_id, const void *msg, s32 msg_len, s32 reliable)
{
    Gti2FilterCb *filter_slot;
    Gti2Socket *sock;
    if (!conn)
        Upper9_AssertFail(g_Gti2AssertConnExpr, g_Gti2CbFileStr, g_Gti2RecvFilterFuncStr, GTI2_ASSERT_RECV_FILTER_LINE);
    if (!conn)
        return 1;
    filter_slot = Gs_ArrayNth(conn->recv_filters, filter_id);
    if (!filter_slot)
        return 1;
    if (!msg_len || !msg) {
        msg = 0;
        msg_len = 0;
    }
    conn->callback_level++;
    conn->socket->callback_level++;
    (*filter_slot)(conn, filter_id, msg, msg_len, reliable);
    conn->callback_level--;
    conn->socket->callback_level--;
    sock = conn->socket;
    if (sock->close_pending && sock->callback_level == 0) {
        Gti2_FreeSocket(sock);
        return 0;
    }
    return 1;
}
