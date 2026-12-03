// FUN_020da3e8 - readable. matched: src/arm9/FUN_020da3e8.c
/* Parse framed crypt-header push messages (push keys, server add/delete, keepalive) from a ServerList stream buffer. */
#include "psz_arm9_final_d.h"

int FdSb_ServerListProcessCryptMsg(FdSbServerList *list)
{
    int status = 0;
    u16 pkt_len;

    if (list->in_buf_len >= 3) {
        do {
            FD_READ_UNALIGNED_U16(pkt_len, list->in_buf);
            pkt_len = FD_NTOHS_S32(pkt_len);
            if (pkt_len > 0x1000) {
                status = 4;
                break;
            }
            if (list->in_buf_len < pkt_len)
                return 0;
            switch (FD_AS_S8(list->in_buf[2])) {
            case 1:
                status = FdSb_HandlePushKey(list, list->in_buf + 3, pkt_len - 3);
                break;
            case 2:
                status = FdSb_HandlePushMessage(list, list->in_buf + 3, pkt_len - 3);
                break;
            case 3:
                if (FdGs_SocketSend(list->sock, list->in_buf, pkt_len, 0) <= 0)
                    return 3;
                break;
            case 4:
                status = FdSb_HandlePushServer(list, list->in_buf + 3, pkt_len - 3);
                break;
            case 5:
                status = FdSb_HandleKeepAlive(list, list->in_buf + 3, pkt_len - 3);
                break;
            case 6:
                status = FdSb_HandleDeleteServer(list, list->in_buf + 3, pkt_len - 3);
                break;
            }
            list->in_buf_len -= pkt_len;
            if (list->in_buf_len < 0)
                FdCrt_AssertFail(FdSb_AssertCryptLeftDat, FdSb_AssertMsgDat, FdSb_AssertFileCryptDat, 0x624);
            if (list->in_buf_len && list->in_buf)
                FdCrt_MemMove(list->in_buf, list->in_buf + pkt_len, list->in_buf_len);
        } while (status == 0 && list->in_buf_len >= 3);
    }
    if (status)
        FdSb_ServerListDisconnect(list);
    return status;
}
