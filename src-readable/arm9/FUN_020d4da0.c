// FUN_020d4da0 - readable. matched: src/arm9/FUN_020d4da0.c
/* Allocate and register a new GT2 connection object with ring buffers, reliable queues, and filter arrays. */
#include "psz_arm9_final_d.h"

int FdGt2_NewIncomingConnection(FdGt2Socket *sock, FdGt2Conn **conn_out, u32 ip, u16 port)
{
    FdGt2Conn *conn = 0;

    if (FdGt2_FindConnection(sock, ip, port))
        return 5;
    conn = FdGt2_AllocConnStruct();
    if (conn) {
        FdCrt_MemSet(conn, 0, sizeof(FdGt2Conn));
        conn->ip = ip;
        conn->port = port;
        conn->socket = sock;
        conn->start_time = FdGs_CurrentTime();
        conn->last_send_time = conn->start_time;
        conn->next_out_seq = 0;
        conn->expected_in_seq = 0;
        if (FdGt2_AllocRingBuf(&conn->in_buf, sock->out_buf_size)) {
            if (FdGt2_AllocRingBuf(&conn->out_buf, sock->in_buf_size)) {
                conn->in_queue = FdGs_DArrayNew(16, 64, 0);
                if (conn->in_queue) {
                    conn->out_queue = FdGs_DArrayNew(16, 64, 0);
                    if (conn->out_queue) {
                        conn->send_filters = FdGs_DArrayNew(4, 2, 0);
                        if (conn->send_filters) {
                            conn->recv_filters = FdGs_DArrayNew(4, 2, 0);
                            if (conn->recv_filters) {
                                FdGs_TableEnter(sock->connections, &conn);
                                *conn_out = FdGt2_FindConnection(sock, ip, port);
                                if (*conn_out)
                                    return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    if (conn) {
        FdGs_Free(conn->in_buf.data);
        FdGs_Free(conn->out_buf.data);
        if (conn->in_queue)
            FdGs_DArrayFree(conn->in_queue);
        if (conn->out_queue)
            FdGs_DArrayFree(conn->out_queue);
        if (conn->send_filters)
            FdGs_DArrayFree(conn->send_filters);
        if (conn->recv_filters)
            FdGs_DArrayFree(conn->recv_filters);
        FdGs_Free(conn);
    }
    return 1;
}
