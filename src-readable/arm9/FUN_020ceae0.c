// FUN_020ceae0 - readable. matched: src/arm9/FUN_020ceae0.c
/* Verify a GameSpy GP peer's incoming MD5 auth handshake packet and send either an auth ack or rejection. */
#include "psz_game_v10.h"

int GpPeer_HandleAuthHandshake(G10GpConn *conn, G10GpPeerNode *peer)
{
    char hash_input[0x103], pid_buf[0x10], nick_buf[0x1f], sig_buf[0x21], expected_sig[0x21];
    int link_state, send_open, peer_pid;
    G10GpConnInner *inner = conn->inner;
    char *msg_end, *msg_start;

    if (peer->state != G10_GP_PEER_STATE_ACTIVE)
        return G10_GP_RESULT_PARAM_ERROR;
    G10_Gt2GetConnState(peer->peer_ip, peer->peer_port, &link_state);
    if (link_state == G10_GP_CONN_STATE_OPEN) {
        peer->state = G10_GP_PEER_STATE_DISCONNECTED;
        return G10_GP_RESULT_OK;
    }
    msg_end = G10_StrStr(peer->recv_buf, G10_GpPeerFinalTag);
    if (msg_end) {
        *msg_end = 0;
        msg_start = peer->recv_buf;
        if (!crt_memcmp(msg_start, G10_GpPeerAuthPrefix, G10_GP_AUTH_PREFIX_LEN)) {
            if (!G10_GpParseKeyValue(msg_start, G10_GpPeerKeyPid, pid_buf, G10_GP_ID_BUF_SIZE)) {
                peer->state = G10_GP_PEER_STATE_DISCONNECTED;
                return G10_GP_RESULT_OK;
            }
            peer_pid = G10_Atoi(pid_buf);
            if (!G10_GpParseKeyValue(peer->recv_buf, G10_GpPeerKeyNick, nick_buf, G10_GP_SEARCH_NICK_MAX)) {
                peer->state = G10_GP_PEER_STATE_DISCONNECTED;
                return G10_GP_RESULT_OK;
            }
            if (!G10_GpParseKeyValue(peer->recv_buf, G10_GpPeerKeySig, sig_buf, 0x21)) {
                peer->state = G10_GP_PEER_STATE_DISCONNECTED;
                return G10_GP_RESULT_OK;
            }
            G10_Sprintf(hash_input, G10_GpPeerAuthHashFmt, inner->password, inner->profile_id, peer_pid);
            G10_GsMd5Digest(hash_input, G10_AS_U32(G10_StrLen(hash_input)), expected_sig);
            if (G10_StrCmp(sig_buf, expected_sig)) {
                G10_GpBufAppendStr(conn, &peer->send_buf, G10_GpPeerAuthFailMsg);
                G10_GpBufAppendStr(conn, &peer->send_buf, G10_GpPeerFinalTag);
                GpPeer_SendBuffer(conn, peer->peer_ip, peer->peer_port, &peer->send_buf, &send_open, 1);
                peer->state = G10_GP_PEER_STATE_DISCONNECTED;
                return G10_GP_RESULT_OK;
            }
            G10_GpBufAppendStr(conn, &peer->send_buf, G10_GpPeerAuthOkMsg);
            G10_GpBufAppendStr(conn, &peer->send_buf, G10_GpPeerFinalTag);
            peer->state = G10_GP_PEER_STATE_READY;
            peer->profile_id = peer_pid;
        } else {
            peer->state = G10_GP_PEER_STATE_DISCONNECTED;
            return G10_GP_RESULT_OK;
        }
        peer->recv_len = 0;
    }
    return G10_GP_RESULT_OK;
}
