// FUN_020da5c4 - readable. matched: src/arm9/FUN_020da5c4.c
/* Frame and transmit a NATNeg relay message to a target server IP and port via the master server. */
#include "psz_upper_v9.h"

s32 Sb_ServerListSendMessage(SbServerList *slist, u32 dest_ip, u16 dest_port, const void *payload, s32 payload_len)
{
    u16 net_len;
    u8 hdr[16];
    u16 raw_len;
    s32 send_err = 0;

    if (slist->state == SB_LIST_STATE_IDLE)
        Sb_ServerListConnectAndSend(slist, 0, 0, SB_SEND_MSG_TYPE, 0);
    if (slist->state == SB_LIST_STATE_IDLE)
        return SB_ERR_CONNECT;
    raw_len = UPPER9_TO_U16(payload_len + SB_SEND_MSG_HDR_SIZE);
    net_len = UPPER9_BSWAP16(raw_len);
    __memcpy(hdr, &net_len, 2);
    hdr[2] = SB_SEND_MSG_TYPE;
    __memcpy(hdr + 3, &dest_ip, 4);
    __memcpy(hdr + 7, &dest_port, 2);
    if ((send_err = Sb_ServerListSendAll(slist, hdr, SB_SEND_MSG_HDR_SIZE)) == 0) {
        if (Gs_SockSend(slist->slsocket, payload, payload_len, 0) < 0)
            return SB_ERR_CONNECT;
        return 0;
    }
    return send_err;
}
