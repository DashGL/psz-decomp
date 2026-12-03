// FUN_020d4340 - readable. matched: src/arm9/FUN_020d4340.c
/* Process a UDP connection-reset notification on a GT2 socket and fail the matching connection if active. */
#include "psz_upper_v9.h"

s32 Gti2_HandleConnectionReset(Gti2Socket *sock, u32 ip, u16 port)
{
    Gti2Connection *conn = Gti2_FindSocketConnection(sock, ip);
    if (sock->recv_dump_cb) {
        if (!Gti2_DumpCallback(sock, conn, ip, port, 1, 0, 0, 0))
            return 0;
    }
    if (!conn)
        return 1;
    if (conn->state == GTI2_STATE_AWAITING_SRV_CHAL) {
        if (!conn->timeout || UPPER9_TO_U32(Gs_CurrentTime() - conn->start_time) < conn->timeout)
            return 1;
        if (!Gti2_ConnectionCleanup(conn, GTI2_CONNECT_RESULT_TIMED_OUT, 1))
            return 0;
    } else {
        if (!Gti2_ConnectionCleanup(conn, GTI2_CONNECT_RESULT_REJECTED, 1))
            return 0;
    }
    return 1;
}
