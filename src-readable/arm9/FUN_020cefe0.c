// FUN_020cefe0 - readable. matched: src/arm9/FUN_020cefe0.c
/* Unlink a GameSpy GP peer node from the connection list, deliver its queued messages, and release it. */
#include "psz_game_v10.h"

void GpPeer_UnlinkAndFlush(G10GpConn *conn, G10GpPeerNode *peer)
{
    G10GpConnInner *inner = conn->inner;
    G10GpPeerNode *prev;

    if (!peer)
        return;
    prev = inner->peer_head;
    if (!prev)
        return;
    if (prev == peer)
        inner->peer_head = peer->next;
    else {
        G10GpPeerNode *cur = prev->next;
        while (cur != peer) {
            if (!cur) {
                G10_AssertFail(G10_GpAssertExprPeerNotFound, G10_GpAssertMsgPeer, G10_GpAssertFilePeer, 0x299);
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        prev->next = peer->next;
    }
    if (G10_DArrayLength(peer->msg_queue)) {
        int head_idx = 0;
        do {
            G10GpPeerMsg *msg = G10_DARRAY_NTH_AS(G10GpPeerMsg, peer->msg_queue, head_idx);
            if (msg->msg_type < G10_GP_PEER_TYPE_THRESHOLD)
                G10_GpNotifyPeerMsg(conn, peer->profile_id, msg->msg_type, msg->buf_ptr + msg->body_offset);
            G10_DArrayDeleteFast(peer->msg_queue, 0);
        } while (G10_DArrayLength(peer->msg_queue));
    }
    G10_GpFreePeerNode(conn, peer);
}
