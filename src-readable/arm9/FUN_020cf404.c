// FUN_020cf404 - readable. matched: src/arm9/FUN_020cf404.c
/* Append incoming bytes to a GameSpy GP peer's receive buffer, allocating the peer or growing its buffer as needed. */
#include "psz_game_v10.h"

void GpPeer_AppendRecvData(int peer_ip, s16 peer_port, const void *payload, int payload_len, int flags, void *conn_ptr)
{
    int conn = G10_AS_INT(conn_ptr);
    G10GpPeerNode *peer = G10_GpFindPeerByAddr(conn, peer_ip, peer_port);
    int capacity;
    int cur_len;
    char *recv_buf;

    if (!peer) {
        peer = G10_GpAllocPeerNode(G10_AS_VOID_PTR(conn), -1, 0);
        if (!peer)
            return;
        peer->state = G10_GP_PEER_STATE_ACTIVE;
        peer->peer_ip = peer_ip;
        peer->peer_port = peer_port;
    }
    capacity = peer->recv_cap;
    cur_len = peer->recv_len;
    recv_buf = peer->recv_buf;
    if (payload_len > capacity - cur_len) {
        int grow_by = G10_GP_RECV_CHUNK_SIZE;
        char *grown_buf;
        if (payload_len >= grow_by)
            grow_by = payload_len;
        capacity = cur_len + grow_by;
        grown_buf = G10_GsRealloc(recv_buf, capacity + 1);
        if (!grown_buf) {
            G10_GsFree(recv_buf);
            G10_GpSetErrorString(G10_AS_VOID_PTR(conn), G10_GpErrOutOfMemRecv);
            G10_GpReportError(G10_AS_VOID_PTR(conn), G10_GP_RESULT_MEM_ERROR, 0);
            return;
        }
        recv_buf = grown_buf;
    }
    G10_MemCopy(recv_buf + cur_len, payload, payload_len);
    peer->recv_buf = recv_buf;
    peer->recv_len += payload_len;
    peer->recv_cap = capacity;
    recv_buf[peer->recv_len] = 0;
}
