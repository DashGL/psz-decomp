// FUN_020d4430 - readable. matched: src/arm9/FUN_020d4430.c
/* Drain all pending UDP datagrams from a GT2 socket, forwarding packets and handling socket-level errors. */
#include "psz_arm9_final_d.h"

int FdGt2_ReceiveMessages(FdGt2Socket *sock)
{
    u8 recv_buf[1500];
    FdSockAddrIn from_addr;
    int addr_len;

    if (FdGs_SocketCanRecv(sock->sock)) {
        do {
            int nbytes;
            addr_len = sizeof(FdSockAddrIn);
            nbytes = FdGs_SocketRecvFrom(sock->sock, recv_buf, sizeof(recv_buf), 0, &from_addr, &addr_len);
            if (nbytes == -1) {
                int err = FdGs_SocketLastError(sock->sock);
                if (err == -15) {
                    u16 port = from_addr.sin_port;
                    if (!FdGt2_HandleConnReset(sock, from_addr.sin_addr, FD_NTOHS_S32(port)))
                        return 0;
                } else if (err == -23) {
                    u16 port = from_addr.sin_port;
                    if (!FdGt2_HandleMsgSizeErr(sock, from_addr.sin_addr, FD_NTOHS_S32(port), 0))
                        return 0;
                } else if (err != -35) {
                    FdGt2_SocketFatalError(sock);
                    return 0;
                }
            } else {
                u16 port = from_addr.sin_port;
                if (!FdGt2_HandleReceivedPacket(sock, recv_buf, nbytes, from_addr.sin_addr, FD_NTOHS_S32(port)))
                    return 0;
            }
        } while (FdGs_SocketCanRecv(sock->sock));
    }
    return 1;
}
