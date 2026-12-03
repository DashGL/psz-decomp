// FUN_020ce8dc - readable. matched: src/arm9/FUN_020ce8dc.c
/* Drive an outgoing GameSpy GP peer session through NAT connect, auth challenge transmission, response parsing, and flush. */
#include "psz_game_v10.h"

int GpPeer_UpdateSession(G10GpConn *conn, G10GpPeerNode *session)
{
    G10GpConnInner *inner = conn->inner;
    int send_closed;
    G10GpProfileNode *profile;
    G10GpPeerNode *other;
    char *msg_end = 0, *response;
    int status, conn_state, release_sig;

    if (!session)
        return G10_GP_RESULT_PARAM_ERROR;
    if (session->state == G10_GP_PEER_SESSION_CLOSED || session->state == G10_GP_PEER_SESSION_INIT)
        return G10_GP_RESULT_PARAM_ERROR;
    switch (session->state) {
    case G10_GP_PEER_SESSION_CONNECTING:
        break;
    case G10_GP_PEER_SESSION_NAT:
        status = G10_GpPeerConnectNat(conn, session);
        if (status)
            return status;
        break;
    case G10_GP_PEER_SESSION_WAIT_CONN:
        G10_Gt2GetConnState(session->peer_ip, session->peer_port, &conn_state);
        if (conn_state != 1)
            break;
        release_sig = 1;
        if (!G10_GpLookupProfile(conn, session->profile_id, &profile)) {
            G10_GpSetErrorString(conn, G10_GpErrPeerProfileMissing);
            return G10_GP_RESULT_PARAM_ERROR;
        }
        G10_GpBufAppendStr(conn, &session->send_buf, G10_GpPeerAuthPrefix);
        G10_GpBufAppendStr(conn, &session->send_buf, G10_GpPeerKeyPid);
        G10_GpBufAppendInt(conn, &session->send_buf, inner->profile_id);
        G10_GpBufAppendStr(conn, &session->send_buf, G10_GpPeerKeyNick);
        G10_GpBufAppendStr(conn, &session->send_buf, inner->nick);
        G10_GpBufAppendStr(conn, &session->send_buf, G10_GpPeerKeySig);
        G10_GpBufAppendStr(conn, &session->send_buf, profile->peer_sig);
        G10_GpBufAppendStr(conn, &session->send_buf, G10_GpPeerFinalTag);
        for (other = inner->peer_head; other; other = other->next) {
            if (other->profile_id == session->profile_id && other != session && other->state <= G10_GP_PEER_SESSION_WAIT_CONN)
                release_sig = 0;
        }
        if (release_sig) {
            G10_GsFree(profile->peer_sig);
            profile->peer_sig = 0;
            if (G10_GpProfileIsEmpty(profile))
                G10_GpProfileRemove(conn, profile);
        }
        session->state = G10_GP_PEER_SESSION_WAIT_AUTH;
        break;
    case G10_GP_PEER_SESSION_WAIT_AUTH:
        if (session->recv_buf)
            msg_end = G10_StrStr(session->recv_buf, G10_GpPeerFinalTag);
        if (!msg_end)
            break;
        *msg_end = 0;
        response = session->recv_buf;
        if (!crt_memcmp(response, G10_GpPeerAuthFailMsg, 7)) {
            ++session->reserved_18;
            if (session->reserved_18 > 1) {
                G10_GpSetErrorString(conn, G10_GpErrPeerAuthRetryMax);
                return G10_GP_RESULT_PARAM_ERROR;
            }
            status = G10_GpPeerConnectDirect(conn, session);
            if (status)
                return status;
        } else if (crt_memcmp(response, G10_GpPeerAuthOkMsg, 6)) {
            G10_GpSetErrorString(conn, G10_GpErrPeerAuthBadResp);
            return G10_GP_RESULT_PARAM_ERROR;
        }
        session->state = G10_GP_PEER_SESSION_READY;
        session->recv_len = 0;
        break;
    }
    if (session->send_buf.len > 0) {
        status = GpPeer_SendBuffer(conn, session->peer_ip, session->peer_port, &session->send_buf, &send_closed, 1);
        if (send_closed || status)
            session->state = G10_GP_PEER_SESSION_CLOSED;
    }
    return G10_GP_RESULT_OK;
}
