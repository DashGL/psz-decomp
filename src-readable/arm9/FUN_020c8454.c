// FUN_020c8454 - readable. matched: src/arm9/FUN_020c8454.c
/* Initiate or attach to a GT2 connection for a remote peer IP/port and 16-byte cookie, tracking it in the peer table. */
#include "psz_game_v10.h"

int Gt2Nat_ConnectPeer(int remote_ip, u16 remote_port, const G10Gt2Cookie *cookie, int timeout)
{
    u8 addr_str[0x18];
    G10Gt2ConnEntry entry;
    G10Gt2PeerSlot key_slot;
    G10Gt2NatMgr *mgr = G10_Gt2GetMgr();
    void *callbacks[4];
    void *conn_ref;
    int found_idx;

    if (!mgr->initialized)
        return G10_GT2_ERR_SOCKET_FAIL;
    if (!remote_ip || !remote_port)
        return G10_GT2_ERR_INVALID_ADDR;
    entry.remote_ip = remote_ip;
    entry.remote_port = remote_port;
    found_idx = G10_DArraySearch(mgr->pending_conns, &entry, G10_FN_PTR(G10_Gt2AddrCmp), 0, 0);
    if (found_idx != -1) {
        G10Gt2ConnEntry *existing = G10_DARRAY_NTH_AS(G10Gt2ConnEntry, mgr->pending_conns, found_idx);
        int conn_state = G10_Gt2GetConnStateByHandle(existing->conn_handle);
        if (conn_state == G10_GT2_STATE_CONNECTED)
            return G10_GT2_ERR_ALREADY_CONN;
        if (conn_state == G10_GT2_STATE_CONNECTING) {
            key_slot.cookie = *cookie;
            found_idx = G10_DArraySearch(mgr->peer_list, &key_slot, G10_FN_PTR(G10_Gt2CookieCmpKey), 0, 0);
            if (found_idx != -1)
                G10_DArrayAppend(G10_DARRAY_NTH_AS(G10Gt2PeerItem, mgr->peer_list, found_idx)->conn_refs, existing);
        }
    } else {
        G10_Gt2AddressToString(remote_ip, remote_port, addr_str);
        callbacks[2] = G10_FN_PTR(G10_Gt2ConnClosedCb);
        callbacks[0] = G10_FN_PTR(G10_Gt2ConnConnectedCb);
        callbacks[3] = G10_FN_PTR(G10_Gt2ConnPingCb);
        callbacks[1] = G10_FN_PTR(Gt2Nat_OnRecvPacket);
        G10_Gt2Connect(mgr->socket_handle, &entry.conn_handle, addr_str, cookie, G10_GT2_COOKIE_LEN, timeout, callbacks, 0);
        G10_DArrayAppend(mgr->pending_conns, &entry);
        key_slot.cookie = *cookie;
        found_idx = G10_DArraySearch(mgr->peer_list, &key_slot, G10_FN_PTR(G10_Gt2CookieCmpKey), 0, 0);
        if (found_idx != -1) {
            conn_ref = G10_DArrayNth(mgr->pending_conns, G10_DArrayLength(mgr->pending_conns) - 1);
            G10_DArrayAppend(G10_DARRAY_NTH_AS(G10Gt2PeerItem, mgr->peer_list, found_idx)->conn_refs, &conn_ref);
        } else
            mgr->flags_30++;
    }
    return G10_GT2_ERR_OK;
}
