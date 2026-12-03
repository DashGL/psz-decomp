// FUN_020cf36c - readable. matched: src/arm9/FUN_020cf36c.c
/* Format a \len\%d\msg\ header, send or buffer the peer message payload + NUL, and refresh timeout. */
#include "psz_upper_v7.h"

s32 Gpi_SendPeerMessageHeader(GpiConnection **conn_ptr, GpiPeer *peer, const char *msg_text, s32 msg_len)
{
    char hdr_buf[32];
    s32 send_err;
    if (!peer)
        return GP_ERR_NETWORK;
    if (!msg_text)
        msg_text = g_GpiEmptyPeerMsg;
    if (msg_len == -1)
        msg_len = Upper7_StrLen(msg_text);
    Upper7_SPrintf(hdr_buf, g_GpiFmtPeerMsgHdr, msg_len);
    send_err = Gpi_SendOrBufferStrToPeer(conn_ptr, peer, hdr_buf);
    if (send_err == GP_ERR_OK) {
        send_err = Gpi_SendOrBufferToPeer(conn_ptr, peer, msg_text, msg_len);
        if (send_err == GP_ERR_OK) {
            send_err = Gpi_SendOrBufferCharToPeer(conn_ptr, peer, 0);
            if (send_err == GP_ERR_OK) {
                peer->timeout_sec = GsTime_GetCurrentSec(0) + GP_PEER_TIMEOUT_SEC;
                send_err = GP_ERR_OK;
            }
        }
    }
    return send_err;
}
