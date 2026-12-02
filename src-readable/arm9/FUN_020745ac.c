// FUN_020745ac - readable. matched: src/arm9/FUN_020745ac.c
/* Mark disconnected wifi peers and verify any pending peer join requests when joins are open. */
#include <psz_gameplay_v5.h>

void WifiLobby_ProcessPendingJoins(WifiLobbySession *session)
{
    s32 has_pending;
    s32 peer_idx;

    if (NetOnline_IsOffline(g_NetOnlineState))
        return;
    has_pending = 0;
    for (peer_idx = 0; peer_idx < NET_MAX_PEERS; peer_idx++) {
        if (!NetSession_IsPeerConnected(peer_idx))
            session->peers[peer_idx].disconnected = 1;
        if (session->peers[peer_idx].state == WIFI_PEER_STATE_JOINING)
            has_pending = 1;
    }
    if (has_pending == 1 && WifiSession_CanAcceptJoins() == 1) {
        s32 accepted_any = 0;

        for (peer_idx = 0; peer_idx < NET_MAX_PEERS; peer_idx++) {
            WifiLobbyPeerSlot *peer = &session->peers[peer_idx];

            if (peer->state == WIFI_PEER_STATE_JOINING) {
                s32 auth_err = -1;

                if (WifiAuth_VerifyPeerJoin(peer->key_data, peer->param_a, peer->param_b,
                                            peer->payload_a, peer->payload_b, &auth_err) >= 0) {
                    accepted_any = 1;
                    WifiSession_NotifyJoin(session->session_handle);
                }
                peer->state = WIFI_PEER_STATE_READY;
            }
        }
        if (accepted_any == 1)
            session->join_notified = 1;
    }
}
