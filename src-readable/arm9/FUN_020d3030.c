// FUN_020d3030 - readable. matched: src/arm9/FUN_020d3030.c
/* Invoke a GT2 socket's send or receive packet dump callback while guarding socket teardown. */
#include "psz_upper_v9.h"

s32 Gti2_DumpCallback(Gti2Socket *sock, Gti2Connection *conn, u32 ip, u16 port, s32 reset, const u8 *msg, s32 msg_len, s32 is_send)
{
    Gti2DumpCb dump_cb;
    if (!sock)
        Upper9_AssertFail(g_Gti2AssertSockExpr, g_Gti2CbFileStr, g_Gti2DumpCbFuncStr, GTI2_ASSERT_DUMP_LINE);
    if (!sock)
        return 1;
    dump_cb = is_send ? sock->send_dump_cb : sock->recv_dump_cb;
    if (!dump_cb)
        return 1;
    if (!msg_len || !msg) {
        msg = 0;
        msg_len = 0;
    }
    sock->callback_level++;
    if (conn)
        conn->callback_level++;
    dump_cb(sock, conn, ip, port, reset, msg, msg_len);
    sock->callback_level--;
    if (conn)
        conn->callback_level--;
    if (sock->close_pending && sock->callback_level == 0) {
        Gti2_FreeSocket(sock);
        return 0;
    }
    return 1;
}
