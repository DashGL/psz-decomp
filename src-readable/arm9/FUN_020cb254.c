// FUN_020cb254 - readable. matched: src/arm9/FUN_020cb254.c
/* Send text immediately over a GT2 peer socket if space permits, buffering any unsent tail. */
#include "psz_upper_v7.h"

s32 Gpi_SendOrBufferToPeer(GpiConnection **conn_ptr, GpiPeer *peer, const void *text, s32 text_len)
{
    if (!peer->out_buf.data)
        Upper7_AssertFailed(g_GpiPeerOutBufExpr, g_GpiBufferFileName, g_GpiSendPeerBufFuncName, GPI_ASSERT_PEER_BUF_LINE);
    {
        s32 sent_len = 0;
        GpiConnection *conn = *conn_ptr;
        if (text_len == 0)
            return sent_len;
        if (peer->out_buf.length - peer->out_buf.consumed == 0 && GsArray_GetLength(peer->messages) == 0) {
            if (text_len <= UPPER7_TO_S32(UPPER7_TO_U32(GsCore_GetFreeSendSpace(peer->ip, peer->port)) - GP_PEER_SEND_OVERHEAD)) {
                GsCore_SendMessage(peer->ip, peer->port, UPPER7_TO_VOIDPTR(conn->peer_header), UPPER7_TO_S32(text), text_len, 1);
                sent_len = text_len;
                text_len = 0;
            } else {
                u32 free_space = UPPER7_TO_U32(GsCore_GetFreeSendSpace(peer->ip, peer->port));
                if (free_space > GP_PEER_SEND_OVERHEAD) {
                    sent_len = UPPER7_TO_S32(free_space - GP_PEER_SEND_OVERHEAD);
                    GsCore_SendMessage(peer->ip, peer->port, UPPER7_TO_VOIDPTR(conn->peer_header), UPPER7_TO_S32(text), sent_len, 1);
                    text_len -= sent_len;
                }
            }
        }
        if (text_len) {
            s32 buf_err = Gpi_AppendStringToBufferLen(conn_ptr, &peer->out_buf, UPPER7_TO_CONST_CHAR_PTR(text) + sent_len, text_len);
            if (buf_err)
                return buf_err;
        }
    }
    return GP_ERR_OK;
}
