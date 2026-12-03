// FUN_0207441c - readable. matched: src/arm9/FUN_0207441c.c
/* Refresh the cached peer status from the network transport when due or forced, and copy name and payload to output. */
#include "psz_game_v8.h"

int PeerQueryMgr_ReadStatus(G8PeerQueryMgr *mgr, void *out_name, void *out_payload)
{
    G8PeerStatusCache *status_cache = &mgr->cache;
    int need_refresh = 0;
    int peer_count, slot_idx, peer_id, query_buf[8];
    G8PeerRecord *peer_rec;
    void *xport;
    if (mgr->refresh_timer == 90 || mgr->force_mode == 2)
        need_refresh = 1;
    mgr->force_mode = 0;
    if (need_refresh == 1) {
        int picked_peer;
        G8_ArmCpuFill8(status_cache, 0, sizeof(G8PeerStatusCache));
        picked_peer = -1;
        G8ListNode_Init(query_buf + 3);
        G8_ArmCpuFill8(query_buf + 3, 0, 20);
        xport = mgr->transport;
        peer_count = 0;
        if (xport) {
            for (slot_idx = 0; slot_idx < G8_LOBBY_SLOT_COUNT && peer_count <= 3; slot_idx++) {
                if (G8Lobby_IsPeerConnected(slot_idx) == 1 && slot_idx != G8Lobby_GetLocalSlot(mgr)) {
                    peer_id = G8Lobby_GetPeerNetId(mgr, slot_idx);
                    if (peer_id >= 0) {
                        query_buf[peer_count] = peer_id;
                        peer_count++;
                    }
                }
            }
            if (peer_count >= 1 && peer_count <= 3)
                G8Transport_QueryPeers(xport, query_buf, peer_count);
            peer_count = G8Transport_PollPeerResult(xport, &picked_peer, query_buf + 3);
        }
        if (peer_count) {
            status_cache->status = peer_count;
            peer_rec = G8FriendList_GetPeerRecord(picked_peer);
            if (peer_rec)
                G8Lobby_CopyName(status_cache->name_buf, peer_rec->name_buf);
            G8Lobby_CopyExtra(status_cache->payload_buf, query_buf + 3);
            mgr->refresh_timer = 0;
        }
    }
    if (status_cache->status) {
        G8Lobby_CopyName(out_name, status_cache->name_buf);
        G8Lobby_CopyExtra(out_payload, status_cache->payload_buf);
    }
    return status_cache->status;
}
