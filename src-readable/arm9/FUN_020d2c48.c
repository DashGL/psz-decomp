// FUN_020d2c48 - readable. matched: src/arm9/FUN_020d2c48.c
/* Invoke a GT2 socket's connect-attempt callback while guarding deferred socket teardown. */
#include "psz_upper_v9.h"

s32 Gti2_ConnectAttemptCallback(Gti2Socket *sock, Gti2Connection *conn, u32 ip, u16 port, s32 latency, const void *msg, s32 msg_len)
{
    if (!sock || !conn)
        Upper9_AssertFail(g_Gti2AssertSockConnExpr, g_Gti2CbFileStr, g_Gti2ConnAttemptFuncStr, GTI2_ASSERT_CONN_ATTEMPT_LINE);
    if (!sock || !conn)
        return 1;
    if (!sock->connect_attempt_cb)
        return 1;
    if (!msg_len || !msg) {
        msg = 0;
        msg_len = 0;
    }
    sock->callback_level++;
    conn->callback_level++;
    sock->connect_attempt_cb(sock, conn, ip, port, latency, msg, msg_len);
    sock->callback_level--;
    conn->callback_level--;
    if (sock->close_pending && sock->callback_level == 0) {
        Gti2_FreeSocket(sock);
        return 0;
    }
    return 1;
}
