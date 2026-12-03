// FUN_020d4174 - readable. matched: src/arm9/FUN_020d4174.c
/* Dispatch a raw UDP datagram received on a GT2 socket to connection acceptance, unreliable delivery, or protocol handlers. */
#include "psz_arm9_final_d.h"

int FdGt2_HandleReceivedPacket(FdGt2Socket *sock, u8 *packet, int len, u32 ip, u32 port)
{
    u32 offset = FD_AS_U32(sock->protocol_offset);
    int remaining = FD_AS_INT(FD_AS_U32(len) - offset);
    u8 *body = packet + offset;
    FdGt2Conn *conn;
    int handled, is_proto, status;

    conn = FdGt2_FindConnection(sock, ip, port);
    if (sock->recv_dump_cb) {
        if (!FdGt2_CallDumpCb(sock, conn, ip, port, 0, packet, len, 0))
            return 0;
    }
    is_proto = remaining > 2 && !FdCrt_MemCmp(body, FdGt2_MagicBytesDat, 2);
    if (!conn) {
        if (!FdGt2_CallUnrecognizedCb(sock, ip, port, packet, len, &handled))
            return 0;
        if (handled)
            return 1;
        if (!is_proto || body[2] != 1) {
            if ((!is_proto || body[2] != 0x68) && !FdGt2_SendClosedToAddr(sock, ip, port))
                return 0;
            return 1;
        }
        if (!sock->connect_attempt_cb)
            return 1;
        status = FdGt2_AcceptIncoming(sock, &conn, ip, port);
        if (status) {
            if (status != 5 && !FdGt2_SendClosedToAddr(sock, ip, port))
                return 0;
            return 1;
        }
    }
    if (conn->state == 7) {
        if ((!is_proto || body[2] != 0x68) && !FdGt2_SendClosedToConn(conn))
            return 0;
        return 1;
    }
    if (is_proto && remaining >= 4 && !FdCrt_MemCmp(body + 2, FdGt2_MagicBytesDat, 2)) {
        body += 2;
        len -= 2;
        packet[3] = packet[1];
        packet[2] = packet[0];
        is_proto = 0;
        packet += 2;
    }
    if (!is_proto) {
        if (conn->state < 5) {
            if (!FdGt2_CallUnrecognizedCb(sock, ip, port, packet, len, &handled))
                return 0;
        } else if (!FdGt2_HandleUnreliable(conn, packet, len)) {
            return 0;
        }
        return 1;
    }
    if (FD_AS_INT(body[2]) < 8)
        return FD_NOT_ZERO(FdGt2_HandleAppMsg(conn, body[2], packet, len));
    return FD_NOT_ZERO(FdGt2_HandleCtrlMsg(conn, body[2], packet, len));
}
