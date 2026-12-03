// FUN_020c9500 - readable. matched: src/arm9/FUN_020c9500.c
//
// Pumps the GameSpy GP Connection Manager socket: flushes queued sends,
// reads incoming packets, extracts `\final\`-delimited messages to dispatch
// operation responses, buddy messages, keepalive/login-ticket/blocklist events,
// and emits periodic keepalive packets after 120 seconds of inactivity.

#include "psz_game_v10.h"

int GpConn_ProcessMainSocket(G10GpConn *conn)
{
    G10GpOp *op;
    int count;
    int eof = 0;
    G10GpConnInner *state = conn->inner;
    int status, more;
    u32 now = G10_GsGetTickCount();
    char *end, *text, *grown;

    do {
        G10_GpFlushQueuedSends(conn, &state->send_buf);
        if (state->send_buf.len > 0)
            state->last_activity_tick = now;
        status = GpSock_SendBuffer(conn, state->cm_sock, &state->send_buf, &eof, 1, G10_GpMainSendKey);
        if (status)
            return status;
        status = GpSock_RecvToBuffer(conn, state->cm_sock, &state->recv_buf, &count, &eof, G10_GpMainSendKey);
        if (status) {
            if (status != 3)
                return status;
            G10_GpSetErrorCode(conn, 5, G10_GpErrMainSockRead);
            G10_GpReportError(conn, 3, 1);
            return 3;
        }
        end = G10_StrStr(state->recv_buf.data, G10_GpTagFinalMain);
        while (end) {
            state->last_activity_tick = now;
            *end = 0;
            count = end - state->recv_buf.data;
            if (count > state->sock_buf_b_len) {
                int grow = count;

                if (grow < 2048)
                    grow = 2048;
                state->sock_buf_b_len += grow;
                grown = G10_GsRealloc(state->sock_buf_b, state->sock_buf_b_len + 1);
                if (!grown) {
                    G10_GpSetErrorString(conn, G10_GpErrOutOfMemMsg);
                    return 1;
                }
                state->sock_buf_b = grown;
            }
            G10_MemCopy(state->sock_buf_b, state->recv_buf.data, count + 1);
            state->recv_buf.len -= end + 7 - state->recv_buf.data;
            G10_MemMove(state->recv_buf.data, end + 7, state->recv_buf.len + 1);
            text = state->sock_buf_b;
            end = G10_StrStr(text, G10_GpTagIdSearch);
            if (end) {
                if (G10_GpFindOperation(conn, &op, G10_Atoi(end + 4))) {
                    status = GpOp_DispatchResponse(conn, op, state->sock_buf_b);
                    if (status)
                        return status;
                }
            } else {
                if (G10_GpCheckErrorResponse(conn, text, 1))
                    return 4;
                text = state->sock_buf_b;
                if (!crt_memcmp(text, G10_GpPrefixBm, 4)) {
                    status = G10_GpHandleBuddyMsg(conn, text);
                    if (status)
                        return status;
                } else if (crt_memcmp(text, G10_GpPrefixKa, 4)) {
                    if (!crt_memcmp(text, G10_GpPrefixLt, 4))
                        G10_GpParseKeyValue(text, G10_GpPrefixLt, state->last_challenge, 25);
                    else if (!crt_memcmp(text, G10_GpPrefixBlk, 5)) {
                        status = G10_GpHandleBlockList(conn, text);
                        if (status)
                            return status;
                    }
                }
            }
            end = G10_StrStr(state->recv_buf.data, G10_GpTagFinalMain);
        }
        if (eof && state->connect_state != 5) {
            G10_GpSetErrorCode(conn, 7, G10_GpErrServerClosed);
            G10_GpReportError(conn, 3, 1);
            return 0;
        }
        more = G10_GpHasBlockingOps(conn);
        if (more)
            G10_GsSleepMs(10);
    } while (more);
    if (now - state->last_activity_tick > G10_GP_KEEPALIVE_MS) {
        G10_GpBufAppendStr(conn, &state->send_buf, G10_GpKeepAliveMsg);
        state->last_activity_tick = now;
    }
    return 0;
}
