// FUN_020c9344 - readable. matched: src/arm9/FUN_020c9344.c
/* Reset a GameSpy GP connection's buffers, reinitialize its profile table, and clear pending operations and status. */
#include "psz_game_v10.h"

int GpConn_Reset(G10GpConn *conn)
{
    G10GpConnInner *inner = conn->inner;
    int status;

    inner->nick[0] = 0;
    inner->uniquenick[0] = 0;
    inner->email[0] = 0;
    inner->cm_sock = -1;
    inner->connect_state = 0;
    inner->recv_buf.len = 0;
    inner->recv_buf.pos = 0;
    inner->recv_buf.cap = 0;
    G10_GsFree(inner->recv_buf.data);
    inner->recv_buf.data = 0;
    inner->recv_buf.data = 0;
    inner->sock_buf_b_len = 0;
    G10_GsFree(inner->sock_buf_b);
    inner->sock_buf_b = 0;
    inner->sock_buf_b = 0;
    inner->send_buf.len = 0;
    inner->send_buf.pos = 0;
    inner->send_buf.cap = 0;
    G10_GsFree(inner->send_buf.data);
    inner->send_buf.data = 0;
    inner->send_buf.data = 0;
    inner->peer_buf_a.len = 0;
    inner->peer_buf_a.pos = 0;
    inner->peer_buf_a.cap = 0;
    G10_GsFree(inner->peer_buf_a.data);
    inner->peer_buf_a.data = 0;
    inner->peer_buf_a.data = 0;
    inner->peer_buf_b.len = 0;
    inner->peer_buf_b.pos = 0;
    inner->peer_buf_b.cap = 0;
    G10_GsFree(inner->peer_buf_b.data);
    inner->peer_buf_b.data = 0;
    inner->peer_buf_b.data = 0;
    G10_GpFreeProfileTable(conn);
    status = G10_GpInitProfileTable(&inner);
    if (status) {
        G10_GpDestroyConn(&inner);
        return status;
    }
    inner->proto_version = 2;
    while (inner->op_list)
        G10_GpFinishOperation(conn, inner->op_list);
    inner->op_list = 0;
    inner->buddy_count = 0;
    G10_GpTableClearStep(conn, G10_FN_PTR(G10_GpBuddyResetCb), 0);
    inner->user_id = 0;
    inner->profile_id = 0;
    inner->sess_key = 0;
    inner->reserved_238 = 0;
    inner->disconnect_flag = 0;
    inner->peer_head = 0;
    inner->last_status_code = -1;
    inner->last_status_str[0] = 0;
    inner->last_loc_str[0] = 0;
    inner->last_activity_tick = 0;
    return G10_GP_RESULT_OK;
}
