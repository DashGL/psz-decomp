// FUN_020d2cf0 - readable. matched: src/arm9/FUN_020d2cf0.c
/* Record the GT2 connection result and invoke the connection's connected callback safely. */
#include "psz_upper_v9.h"

s32 Gti2_ConnectedCallback(Gti2Connection *conn, s32 result, const void *msg, s32 msg_len)
{
    Gti2Socket *sock;
    if (!conn)
        Upper9_AssertFail(g_Gti2AssertConnExpr, g_Gti2CbFileStr, g_Gti2ConnCbFuncStr, GTI2_ASSERT_CONNECTED_LINE);
    if (!conn)
        return 1;
    conn->connect_result = result;
    if (!conn->connected_cb)
        return 1;
    if (!msg_len || !msg) {
        msg = 0;
        msg_len = 0;
    }
    conn->callback_level++;
    conn->socket->callback_level++;
    conn->connected_cb(conn, result, msg, msg_len);
    conn->callback_level--;
    conn->socket->callback_level--;
    sock = conn->socket;
    if (sock->close_pending && sock->callback_level == 0) {
        Gti2_FreeSocket(sock);
        return 0;
    }
    return 1;
}
