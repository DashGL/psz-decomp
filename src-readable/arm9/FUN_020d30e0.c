// FUN_020d30e0 - readable. matched: src/arm9/FUN_020d30e0.c
/* Invoke a GT2 socket's unrecognized-message callback and report whether the packet was handled. */
#include "psz_upper_v9.h"

s32 Gti2_UnrecognizedMsgCallback(Gti2Socket *sock, u32 ip, u16 port, u8 *msg, s32 msg_len, s32 *handled)
{
    *handled = 0;
    if (!sock)
        Upper9_AssertFail(g_Gti2AssertSockExpr, g_Gti2CbFileStr, g_Gti2UnrecogFuncStr, GTI2_ASSERT_UNRECOG_LINE);
    if (!sock)
        return 1;
    if (!sock->unrecognized_msg_cb)
        return 1;
    if (!msg_len || !msg) {
        msg = 0;
        msg_len = 0;
    }
    sock->callback_level++;
    *handled = sock->unrecognized_msg_cb(sock, ip, port, msg, msg_len);
    sock->callback_level--;
    if (sock->close_pending && sock->callback_level == 0) {
        Gti2_FreeSocket(sock);
        return 0;
    }
    return 1;
}
