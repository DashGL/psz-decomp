// FUN_020cb574 - readable. matched: src/arm9/FUN_020cb574.c
/* Transmit buffered GameSpy GP peer bytes over GT2 reliable transport, optionally compacting, and report link state. */
#include "psz_game_v10.h"

int GpPeer_SendBuffer(G10GpConn *conn, int peer_ip, u16 peer_port, G10GpNetBuf *net_buf, int *out_open, int compact)
{
    G10GpConnInner *inner = conn->inner;
    int sent = 0;
    int remaining;
    char *base;
    int pos, len, conn_state;

    if (!net_buf)
        G10_AssertFail(G10_GpAssertBufNotNull, G10_GpAssertMsgBuf, G10_GpAssertFilePeerSend, 0x265);
    base = net_buf->data;
    len = net_buf->len;
    pos = net_buf->pos;
    remaining = len - pos;
    if (!remaining)
        return G10_GP_RESULT_OK;
    if (remaining <= G10_Gt2GetSendFree(peer_ip, peer_port) - G10_GP_SEND_HEADER_OVERHEAD) {
        G10_Gt2SendReliable(peer_ip, peer_port, inner->peer_cookie, base + pos, remaining, 1);
        sent = remaining;
        remaining = 0;
    } else {
        do {
            int avail = G10_Gt2GetSendFree(peer_ip, peer_port) - G10_GP_SEND_HEADER_OVERHEAD;
            if (G10_AS_U32(avail) <= G10_GP_SEND_HEADER_OVERHEAD)
                break;
            if (G10_Gt2SendReliable(peer_ip, peer_port, inner->peer_cookie, base + (pos + sent), avail, 1) == G10_GP_SEND_ERR_WOULDBLOCK)
                break;
            sent += avail;
            remaining -= avail;
        } while (remaining);
    }
    if (compact) {
        if (sent) {
            G10_MemMove(base, base + sent, remaining + 1);
            len -= sent;
        }
    } else
        pos += sent;
    net_buf->len = len;
    net_buf->pos = pos;
    G10_Gt2GetConnState(peer_ip, peer_port, &conn_state);
    if (conn_state == G10_GP_CONN_STATE_OPEN)
        *out_open = 1;
    else
        *out_open = 0;
    return G10_GP_RESULT_OK;
}
