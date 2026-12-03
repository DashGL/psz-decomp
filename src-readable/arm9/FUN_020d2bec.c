// FUN_020d2bec - readable. matched: src/arm9/FUN_020d2bec.c
/* Invoke a GT2 socket's error callback with reentrancy tracking and deferred free. */
#include "psz_upper_v8.h"

s32 Gti2_SocketErrorCallback(Gti2Socket *sock)
{
    if (!sock)
        Upper8_AssertFail(g_Gti2AssertSocketExpr, g_Gti2AssertCallbackFileSym, g_Gti2AssertSockErrCbFunc, GTI2_CB_ASSERT_SOCKERR_LINE);
    if (!sock)
        return 1;
    if (!sock->socket_error_cb)
        return 1;
    sock->callback_level++;
    sock->socket_error_cb(sock);
    sock->callback_level--;
    if (sock->close_pending && sock->callback_level == 0) {
        Gti2_FreeSocket(sock);
        return 0;
    }
    return 1;
}
