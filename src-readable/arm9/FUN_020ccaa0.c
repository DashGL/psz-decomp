// FUN_020ccaa0 - readable. matched: src/arm9/FUN_020ccaa0.c
/* Disconnect a GameSpy GP session, optionally sending logout, closing the socket, and freeing buffers/ops/peers. */
#include "psz_game_v10.h"

void GpConn_Disconnect(G10GpConn *conn, int tell_server)
{
    G10GpConnInner *inner = conn->inner;
    int state = inner->connect_state;

    if (state == G10_GP_CONNECT_STATE_DISCONN)
        return;
    if (state) {
        int closed;
        if (tell_server && state == G10_GP_CONNECT_STATE_CONNECTED) {
            G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagLogout);
            G10_GpBufAppendInt(conn, &inner->send_buf, inner->sess_key);
            G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagFinal);
        }
        GpSock_SendBuffer(conn, inner->cm_sock, &inner->send_buf, &closed, 1, G10_GpLogoutSendKey);
        if (inner->cm_sock != -1) {
            G10_SockShutdown(inner->cm_sock, 2);
            G10_SockClose(inner->cm_sock);
            inner->cm_sock = -1;
        }
        inner->connect_state = G10_GP_CONNECT_STATE_DISCONN;
        inner->user_id = 0;
        inner->profile_id = 0;
    }
    G10_GsFree(inner->recv_buf.data);
    inner->recv_buf.data = 0;
    G10_GsFree(inner->sock_buf_b);
    inner->sock_buf_b = 0;
    G10_GsFree(inner->send_buf.data);
    inner->send_buf.data = 0;
    G10_GsFree(inner->peer_buf_a.data);
    inner->peer_buf_a.data = 0;
    G10_GsFree(inner->peer_buf_b.data);
    inner->peer_buf_b.data = 0;
    while (inner->op_list)
        G10_GpFinishOperation(conn, inner->op_list);
    inner->op_list = 0;
    {
        G10GpPeerNode *cur = inner->peer_head;
        while (cur) {
            G10GpPeerNode *peer = cur;
            cur = cur->next;
            G10_GpFreePeerNode(conn, peer);
        }
    }
    inner->peer_head = 0;
    while (!G10_GpTableClearStep(conn, G10_FN_PTR(G10_GpBuddyFreeCb), 0));
}
