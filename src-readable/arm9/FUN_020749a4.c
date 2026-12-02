// FUN_020749a4 - readable. matched: src/arm9/FUN_020749a4.c
/* Handle an incoming wifi peer handshake ack, advancing state 2 -> 3 or replying in state 4. */
#include <psz_gameplay_v5.h>

void WifiLobby_HandlePeerAck(WifiLobbySession *session, WifiAckPacket *ack_pkt)
{
    s32 peer_slot = ack_pkt->sender_slot;
    s32 local_slot;
    WifiAckReply reply_pkt;

    if (peer_slot != ack_pkt->sender_byte || peer_slot < 0 || peer_slot >= NET_MAX_PEERS)
        return;
    local_slot = WifiLobby_GetLocalSlot(session);
    peer_slot = ack_pkt->sender_slot;
    if (peer_slot == local_slot || ack_pkt->target_slot != local_slot)
        return;
    {
        WifiLobbyPeerSlot *peer = &session->peers[peer_slot];

        peer->ack_received = 1;
        switch (peer->state) {
        case WIFI_PEER_STATE_WAIT_ACK:
            peer->state = WIFI_PEER_STATE_JOINING;
            break;
        case WIFI_PEER_STATE_READY:
            WifiAckReply_Init(&reply_pkt);
            reply_pkt.from_slot = local_slot;
            reply_pkt.to_slot = ack_pkt->sender_slot;
            NetTransport_SendPacket(&reply_pkt);
            break;
        }
    }
}
