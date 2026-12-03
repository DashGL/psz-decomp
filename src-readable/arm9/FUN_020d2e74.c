// FUN_020d2e74 - readable. matched: src/arm9/FUN_020d2e74.c
/* Invoke a GT2 connection's ping callback with callback-depth guards and deferred socket free. */
#include "psz_upper_v8.h"

s32 Gti2_PingCallback(Gti2Connection *conn, s32 latency)
{
    if (!conn)
        Upper8_AssertFail(g_Gti2AssertConnExpr, g_Gti2AssertCallbackFile, g_Gti2AssertPingCbFunc, GTI2_CB_ASSERT_PING_LINE);
    if (!conn)
        return 1;
    if (!conn->callbacks.ping)
        return 1;
    conn->callback_level++;
    conn->socket->callback_level++;
    conn->callbacks.ping(conn, latency);
    conn->callback_level--;
    conn->socket->callback_level--;
    if (conn->socket->close_pending && conn->socket->callback_level == 0) {
        Gti2_FreeSocket(conn->socket);
        return 0;
    }
    return 1;
}
