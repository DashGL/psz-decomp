// FUN_020cec58 - readable. matched: src/arm9/FUN_020cec58.c
/* Flush queued peer messages over GT2 once the peer's direct output buffer is empty. */
#include "psz_upper_v7.h"

s32 Gpi_SendPeerMessages(GpiConnection **conn_ptr, GpiPeer *peer)
{
    s32 peer_closed;
    if (!peer)
        return GP_ERR_NETWORK;
    if (peer->out_buf.length)
        return GP_ERR_OK;
    while (GsArray_GetLength(peer->messages)) {
        GpiBuffer *msg_buf = GsArray_Nth(peer->messages, 0);
        s32 send_err = Gpi_SendPeerBufferChunk(conn_ptr, peer->ip, peer->port, msg_buf, &peer_closed, 0);
        if (peer_closed || send_err) {
            peer->state = GP_PEER_STATE_CLOSED;
            return GP_ERR_OK;
        }
        if (msg_buf->consumed != msg_buf->length)
            break;
        GsArray_FreeAndDeleteAt(peer->messages, 0);
    }
    return GP_ERR_OK;
}
