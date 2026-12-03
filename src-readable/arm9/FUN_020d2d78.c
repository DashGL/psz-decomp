// FUN_020d2d78 - readable. matched: src/arm9/FUN_020d2d78.c
/* Deliver an incoming payload to a GT2 connection's received callback while guarding socket close. */
#include "psz_upper_v9.h"

s32 Gti2_ReceivedCallback(Gti2Connection *conn, const void *msg, s32 msg_len, s32 reliable)
{
    Gti2Socket *sock;
    if (!conn)
        Upper9_AssertFail(g_Gti2AssertConnExpr, g_Gti2CbFileStr, g_Gti2RecvCbFuncStr, GTI2_ASSERT_RECEIVED_LINE);
    if (!conn)
        return 1;
    if (!conn->received_cb)
        return 1;
    if (!msg_len || !msg) {
        msg = 0;
        msg_len = 0;
    }
    conn->callback_level++;
    conn->socket->callback_level++;
    conn->received_cb(conn, msg, msg_len, reliable);
    conn->callback_level--;
    conn->socket->callback_level--;
    sock = conn->socket;
    if (sock->close_pending && sock->callback_level == 0) {
        Gti2_FreeSocket(sock);
        return 0;
    }
    return 1;
}
