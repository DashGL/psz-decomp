// FUN_020cb474 - readable. matched: src/arm9/FUN_020cb474.c
/* Flush pending bytes from a GameSpy GP network buffer over a socket and optionally compact the remaining tail. */
#include "psz_game_v10.h"

int GpSock_SendBuffer(void *conn, int sock, G10GpNetBuf *net_buf, int *out_closed, int compact, const void *key)
{
    int closed, chunk_sent, total_sent;
    char *base;
    int len, pos, remaining;

    if (!net_buf)
        G10_AssertFail(G10_GpAssertBufNotNull, G10_GpAssertMsgBuf, G10_GpAssertFileSend, 0x227);
    base = net_buf->data;
    len = net_buf->len;
    pos = net_buf->pos;
    remaining = len - pos;
    total_sent = 0;
    if (!remaining)
        return G10_GP_RESULT_OK;
    do {
        int status = G10_GpSockSendChunk(conn, sock, base + (pos + total_sent), remaining, &closed, &chunk_sent, key);
        if (status)
            return status;
        if (chunk_sent) {
            total_sent += chunk_sent;
            remaining -= chunk_sent;
        }
    } while (chunk_sent && remaining);
    if (compact) {
        if (total_sent > 0) {
            G10_MemMove(base, base + total_sent, remaining + 1);
            len -= total_sent;
        }
    } else
        pos += total_sent;
    if (len < 0)
        G10_AssertFail(G10_GpAssertLenNonNeg, G10_GpAssertMsgBuf, G10_GpAssertFileSend, 0x24c);
    if (pos < 0)
        G10_AssertFail(G10_GpAssertPosNonNeg, G10_GpAssertMsgBuf, G10_GpAssertFileSend, 0x24d);
    if (pos > len)
        G10_AssertFail(G10_GpAssertPosLeLen, G10_GpAssertMsgBuf, G10_GpAssertFileSend, 0x24e);
    net_buf->len = len;
    net_buf->pos = pos;
    if (out_closed)
        *out_closed = closed;
    return G10_GP_RESULT_OK;
}
