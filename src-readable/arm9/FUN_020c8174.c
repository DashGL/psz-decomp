// FUN_020c8174 - readable. matched: src/arm9/FUN_020c8174.c
/* Route an incoming GT2 packet by matching its 16-byte peer cookie or falling back to the default receive handler. */
#include "psz_game_v10.h"

void Gt2Nat_OnRecvPacket(int conn, const char *data, int len, int reliable)
{
    G10Gt2NatMgr *mgr = G10_Gt2GetMgr();
    G10Gt2QueryKey query;

    if (len >= G10_GT2_COOKIE_LEN) {
        int peer_idx;
        G10_COPY_GT2_COOKIE(&query.cookie, data);
        peer_idx = G10_DArraySearch(mgr->peer_list, &query, G10_FN_PTR(G10_Gt2CookieCmpQuery), 0, 0);
        if (peer_idx != -1) {
            G10Gt2PeerItem *peer = G10_DARRAY_NTH_AS(G10Gt2PeerItem, mgr->peer_list, peer_idx);
            if (peer->recv_cb) {
                int remote_ip = G10_Gt2GetRemoteIp(conn);
                int remote_port = G10_Gt2GetRemotePort(conn);
                len -= G10_GT2_COOKIE_LEN;
                data += G10_GT2_COOKIE_LEN;
                peer->recv_cb(remote_ip, remote_port, data, len, reliable, peer->user_data);
                return;
            }
        }
    }
    if (mgr->on_recv) {
        int remote_ip = G10_Gt2GetRemoteIp(conn);
        int remote_port = G10_Gt2GetRemotePort(conn);
        mgr->on_recv(remote_ip, remote_port, data, len, reliable, mgr->user_data);
    }
}
