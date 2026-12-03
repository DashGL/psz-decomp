// FUN_020d6548 - readable. matched: src/arm9/FUN_020d6548.c
/* Drain all pending UDP datagrams on a QR2 socket and dispatch each to the query parser. */
#include "psz_upper_v8.h"

void Qr2_ThinkReceive(Qr2Rec *rec)
{
    s32 sender_addr[2];
    s32 addr_len = QR2_SOCKADDR_LEN;
    if (rec->owns_socket) {
        while (Gs_CanReceiveOnSocket(rec->hbsock)) {
            s32 recv_len = Gs_RecvFrom(rec->hbsock, g_Qr2RecvBuf, QR2_RECV_BUF_MAX, 0, sender_addr, &addr_len);
            if (recv_len != -1) {
                g_Qr2RecvBuf[recv_len] = 0;
                Qr2_ParseQuery(rec, g_Qr2RecvBuf, recv_len, sender_addr);
            }
        }
    }
}
