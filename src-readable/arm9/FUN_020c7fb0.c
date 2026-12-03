// FUN_020c7fb0 - readable. matched: src/arm9/FUN_020c7fb0.c
/* Handle a GT2 connection completion event, removing rejected attempts and dispatching per-peer or fallback callbacks. */
#include "psz_game_v10.h"

void Gt2Nat_OnConnected(void *conn, int result)
{
    int peer_count, mapped_res, idx;
    G10Gt2ConnEntry del_key, search_key;
    G10Gt2NatMgr *mgr = G10_Gt2GetMgr();

    switch (result) {
    case G10_GT2_RES_FAILED:
        mapped_res = G10_GT2_RES_FAILED;
        break;
    case G10_GT2_RES_REJECTED:
        mapped_res = G10_GT2_RES_REJECTED;
        break;
    case G10_GT2_RES_TIMEDOUT:
        mapped_res = G10_GT2_RES_TIMEDOUT;
        break;
    case G10_GT2_RES_OK:
        mapped_res = G10_GT2_RES_OK;
        break;
    default:
        mapped_res = G10_GT2_RES_UNKNOWN;
        break;
    }
    if (result == G10_GT2_RES_REJECTED) {
        int found;
        del_key.remote_ip = G10_Gt2GetRemoteIp(G10_AS_INT(conn));
        del_key.remote_port = G10_Gt2GetRemotePort(G10_AS_INT(conn));
        found = G10_DArraySearch(mgr->pending_conns, &del_key, G10_FN_PTR(G10_Gt2AddrCmp), 0, 0);
        if (found != -1)
            G10_DArrayDeleteFast(mgr->pending_conns, found);
    }
    peer_count = G10_DArrayLength(mgr->peer_list);
    for (idx = 0; idx < peer_count; idx++) {
        G10Gt2PeerItem *peer = G10_DARRAY_NTH_AS(G10Gt2PeerItem, mgr->peer_list, idx);
        int ref_idx;
        search_key.remote_ip = G10_Gt2GetRemoteIp(G10_AS_INT(conn));
        search_key.remote_port = G10_Gt2GetRemotePort(G10_AS_INT(conn));
        ref_idx = G10_DArraySearch(peer->conn_refs, &search_key, G10_FN_PTR(G10_Gt2AddrCmp), 0, 0);
        if (ref_idx != -1) {
            if (peer->connected_cb) {
                int rejected = G10_SELECT_BOOL(result == G10_GT2_RES_REJECTED);
                int remote_ip = G10_Gt2GetRemoteIp(G10_AS_INT(conn));
                u16 remote_port = G10_Gt2GetRemotePort(G10_AS_INT(conn));
                peer->connected_cb(remote_ip, remote_port, mapped_res, rejected, peer->user_data);
            }
            G10_DArrayDeleteFast(peer->conn_refs, ref_idx);
            return;
        }
    }
    if (mgr->flags_30 > 0) {
        if (mgr->on_connected) {
            int rejected = G10_SELECT_BOOL(result == G10_GT2_RES_REJECTED);
            int remote_ip = G10_Gt2GetRemoteIp(G10_AS_INT(conn));
            u16 remote_port = G10_Gt2GetRemotePort(G10_AS_INT(conn));
            mgr->on_connected(remote_ip, remote_port, mapped_res, rejected, mgr->user_data);
        }
        mgr->flags_30--;
    }
}
