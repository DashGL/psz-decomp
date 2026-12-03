// FUN_020cb330 - readable. matched: src/arm9/FUN_020cb330.c
/* Read available bytes from a non-blocking GameSpy GP socket into a growable buffer up to 128 KiB per call. */
#include "psz_game_v10.h"

int GpSock_RecvToBuffer(void *conn, int sock, G10GpNetBuf *net_buf, int *out_read, int *out_eof, const char *recv_key)
{
    char *data;
    int len, cap, chunk, total_read, eof;

    if (sock == -1)
        G10_AssertFail(G10_GpAssertSockValid, G10_GpAssertMsgBuf, G10_GpAssertFileRecv, 0x1b3);
    if (!net_buf)
        G10_AssertFail(G10_GpAssertRecvBuf, G10_GpAssertMsgBuf, G10_GpAssertFileRecv, 0x1b4);
    if (!out_read)
        G10_AssertFail(G10_GpAssertOutRead, G10_GpAssertMsgBuf, G10_GpAssertFileRecv, 0x1b5);
    if (!out_eof)
        G10_AssertFail(G10_GpAssertOutEof, G10_GpAssertMsgBuf, G10_GpAssertFileRecv, 0x1b6);
    data = net_buf->data;
    len = net_buf->len;
    cap = net_buf->cap;
    total_read = 0;
    eof = 0;
    do {
        if (len + G10_GP_RECV_CHUNK_SIZE > cap) {
            cap = len + G10_GP_RECV_CHUNK_SIZE;
            data = G10_GsRealloc(data, cap + 1);
            if (!data) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemSock);
                return G10_GP_RESULT_MEM_ERROR;
            }
            net_buf->cap = cap;
            net_buf->data = data;
        }
        chunk = G10_SockRecv(sock, data + len, cap - len, 0);
        if (chunk == -1) {
            int err = G10_SockGetError(sock);
            if (err != G10_SOCK_EWOULDBLOCK_A && err != G10_SOCK_EWOULDBLOCK_B && err != G10_SOCK_EWOULDBLOCK_C) {
                G10_GpSetErrorString(conn, G10_GpErrSockRecvFail);
                return G10_GP_RESULT_PARAM_ERROR;
            }
        } else if (!chunk)
            eof = 1;
        else {
            len += chunk;
            total_read += chunk;
        }
        data[len] = 0;
    } while (chunk >= 0 && !eof && total_read < G10_GP_RECV_MAX_BURST);
    net_buf->data = data;
    net_buf->len = len;
    net_buf->cap = cap;
    *out_read = total_read;
    *out_eof = eof;
    return G10_GP_RESULT_OK;
}
