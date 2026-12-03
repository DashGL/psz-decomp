// FUN_020d4f50 - readable. matched: src/arm9/FUN_020d4f50.c
/* Send a UDP datagram over a GT2 socket, invoking error handlers on send failure or the send-dump callback on success. */
#include "psz_arm9_final_d.h"

int FdGt2_SocketSend(FdGt2Socket *sock, u32 ip, int port, void *payload, int len)
{
    int err;

    FdGt2_ApplySendOffset(&payload, &len);
    if (sock->protocol_type != 3 && !FdGs_SocketCanSend(sock->sock))
        return 1;
    {
        FdSockAddrIn dst = {0};
        dst.sin_family = 2;
        dst.sin_addr = ip;
        dst.sin_port = FD_NTOHS(port);
        if (FdGs_SocketSendTo(sock->sock, payload, len, 0, &dst, sizeof(FdSockAddrIn)) == -1) {
            err = FdGs_SocketLastError(sock->sock);
            if (err == -15) {
                if (!FdGt2_HandleConnReset(sock, ip, port))
                    return 0;
            } else if (err == -23) {
                if (!FdGt2_HandleMsgSizeErr(sock, ip, port, 1))
                    return 0;
            } else if (err == -42 || err == -6) {
                return 1;
            } else if (err == -42 || err == -6) {
                return 1;
            } else if (err != -35) {
                FdGt2_SocketFatalError(sock);
                return 0;
            }
        } else if (sock->send_dump_cb) {
            FdGt2Conn *conn = FdGt2_FindConnection(sock, ip, port);
            if (!FdGt2_CallDumpCb(sock, conn, ip, port, 0, payload, len, 1))
                return 0;
        }
    }
    return 1;
}
