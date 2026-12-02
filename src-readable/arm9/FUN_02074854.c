// FUN_02074854 - readable. matched: src/arm9/FUN_02074854.c
/* Handle a peer status sync packet and rebuild the active peer status list for the net layer. */
#include <psz_game_v6.h>

void NetSession_HandlePeerStatus(G6NetSessionCtrl *session, G6NetPeerStatusPkt *pkt)
{
    if (NetSession_IsConnected(session) == 1) {
        s32 peer_idx = pkt->peer_slot;
        if (peer_idx == pkt->sender_slot) {
            s32 local_idx = NetSession_GetLocalSlot(session);
            if (peer_idx != local_idx && local_idx >= 0 && local_idx < G6_PARTY_MEMBER_COUNT) {
                s8 out_states[G6_PARTY_MEMBER_COUNT];
                s32 slot_idx;
                s32 max_peers;

                session->peer_status[peer_idx] = pkt->peer_states[local_idx];
                for (slot_idx = 0; slot_idx < G6_NET_PEER_SLOT_LIMIT; slot_idx++)
                    out_states[slot_idx] = 0;
                max_peers = session->peer_limit;
                if (max_peers < 0 || max_peers > G6_NET_PEER_SLOT_LIMIT)
                    max_peers = 0;
                {
                    s32 out_count = 0;
                    for (slot_idx = 0; slot_idx < G6_PARTY_MEMBER_COUNT && out_count < max_peers; slot_idx++) {
                        switch (session->peer_status[slot_idx]) {
                        case 0:
                            break;
                        case 1:
                            out_states[out_count] = 1;
                            out_count++;
                            break;
                        case 2:
                            out_states[out_count] = -1;
                            out_count++;
                            break;
                        }
                    }
                }
                NetPeer_ApplyStatusList(out_states, max_peers);
            }
        }
    }
}
