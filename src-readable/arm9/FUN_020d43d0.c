// FUN_020d43d0 - readable. matched: src/arm9/FUN_020d43d0.c
/* Handle a remote close/reset datagram by firing unrecognized-message and closing the connection. */
#include "psz_upper_v8.h"

s32 Gti2_HandleCloseOrReset(Gti2Socket *sock, u32 ip, u16 port, s32 dump_arg)
{
    Gti2Connection *conn = Gti2_FindConnection(sock, ip, port);
    if (sock->unrecognized_msg_cb) {
        if (Gti2_UnrecognizedMsgCallback(sock, conn, ip, port, 1, 0, 0, dump_arg) == 0)
            return 0;
    }
    if (!conn)
        return 1;
    if (Gti2_ConnectionCleanup(conn, GTI2_CONNECT_RESULT_TIMED_OUT, 1))
        return 1;
    return 0;
}
