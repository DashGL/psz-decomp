// FUN_020bae44 - readable. matched: src/arm9/FUN_020bae44.c
/* Stamp sender AID, meter outgoing bytes, deliver locally on host, and enqueue to send ring. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void WmTransport_SendPacket(WmTransportPeerCpp *wm, WmPacketHeader *packet)
{
    s32 no_remote_peers;
    s32 peer_idx;

    wm->tx_bytes += packet->word_len * 4;
    packet->sender_aid = wm->GetLocalAid();
    switch (wm->state) {
    case WM_STATE_HOST:
        NetBase_DeliverPacket(wm, packet);
        no_remote_peers = 1;
        for (peer_idx = 1; peer_idx < WM_MAX_PEERS; peer_idx++) {
            if (wm->peer_states[peer_idx] == 1) {
                no_remote_peers = 0;
                break;
            }
        }
        if (no_remote_peers)
            return;
        break;
    case WM_STATE_CLIENT:
        break;
    default:
        return;
    }
    if (!RingBuf_WritePacket(&wm->send_ring, packet))
        wm->Disconnect();
}

#ifdef __cplusplus
}
#endif
