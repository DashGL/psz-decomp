// FUN_020bd3dc - readable. matched: src/arm9/FUN_020bd3dc.c
/* Drain queued packets from each active peer RingBuffer and transmit via DWC_SendReliable. */
#include <psz_engine.h>

void WifiSession_FlushPeerQueues(WifiSession *session)
{
    s32 peer_idx;

    for (peer_idx = 0; peer_idx < WIFI_PEER_MAX; peer_idx++) {
        if (session->peer_queues[peer_idx]) {
            void *pkt_buf = psz_alloc_array_aligned(WIFI_PACKET_MTU, WIFI_PACKET_ALIGN);

            if (pkt_buf) {
                s32 pkt_size = RingBuf_PopPackets(session->peer_queues[peer_idx], pkt_buf, WIFI_PACKET_MTU);

                if (pkt_size > 0 && !DWC_SendReliable(ENGINE_TO_U8(peer_idx), pkt_buf, pkt_size))
                    RingBuf_RollbackRead(session->peer_queues[peer_idx]);
                psz_delete_array(pkt_buf);
            }
        }
    }
}
