// FUN_020d350c - readable. matched: src/arm9/FUN_020d350c.c
/* Open an outgoing GT2 connection to a remote address, optionally blocking until handshake completes. */
#include "psz_upper_v9.h"

s32 Gti2_Connect(Gti2Socket *sock, Gti2Connection **conn_out, const char *remote_addr, const void *msg, s32 msg_len, u32 timeout, s32 callbacks, s32 blocking)
{
    Gti2Connection *conn;
    u32 ip;
    u16 port;

    if (!Gti2_StringToAddress(remote_addr, &ip, &port) || !ip || !port)
        return GTI2_RESULT_ADDRESS_ERROR;
    if ((UPPER9_BSWAP32_BYTE(ip) & GTI2_MULTICAST_MASK) == GTI2_MULTICAST_MASK)
        return GTI2_RESULT_ADDRESS_ERROR;
    {
        s32 status = Gti2_NewOutgoingConnection(sock, &conn, ip, port);
        if (status)
            return status;
        conn->timeout = timeout;
        status = Gti2_StartConnectionAttempt(conn, msg, msg_len, callbacks);
        if (status) {
            Gti2_FreeConnection(conn);
            return status;
        }
        if (!blocking) {
            if (conn_out)
                *conn_out = conn;
            return 0;
        }
        conn->callback_level++;
        do {
            Gti2_ThinkSocket(sock);
            status = UPPER9_BOOL_SELECT(conn->state >= GTI2_STATE_CONNECTED);
            if (!status)
                Gs_MsSleep(1);
        } while (!status);
    }
    conn->callback_level--;
    if (conn->state == GTI2_STATE_CONNECTED)
        *conn_out = conn;
    return conn->connect_result;
}
