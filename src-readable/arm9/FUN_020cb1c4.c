// FUN_020cb1c4 - readable. matched: src/arm9/FUN_020cb1c4.c
/* Transmit buffered bytes on a GP TCP socket and classify nonblocking vs fatal send errors. */
#include "psz_upper_v7.h"

s32 Gpi_SendFromBuffer(GpiConnection **conn_ptr, s32 sock_fd, const void *send_buf, s32 send_len,
                       s32 *out_closed, s32 *out_sent, const char *ctx_tag)
{
    s32 sent_bytes = GsSocket_Send(sock_fd, send_buf, send_len, 0);
    if (sent_bytes == -1) {
        s32 sock_err = GsSocket_GetLastError(sock_fd);
        if (sock_err != GP_SOCK_WOULDBLOCK_A && sock_err != GP_SOCK_WOULDBLOCK_B && sock_err != GP_SOCK_WOULDBLOCK_C) {
            if (ctx_tag[0] == 'P' && ctx_tag[1] == 'R')
                return GP_ERR_NETWORK;
            Gpi_SetError(conn_ptr, GP_ERR_CODE_SEND_FAIL, g_GpiErrSocketSend);
            Gpi_CallErrorCallback(conn_ptr, GP_ERR_NETWORK, 0);
            return GP_ERR_NETWORK;
        }
        *out_sent = 0;
        *out_closed = 0;
    } else if (sent_bytes == 0) {
        *out_sent = 0;
        *out_closed = 1;
    } else {
        *out_sent = sent_bytes;
        *out_closed = 0;
    }
    return GP_ERR_OK;
}
