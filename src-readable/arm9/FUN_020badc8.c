// FUN_020badc8 - readable. matched: src/arm9/FUN_020badc8.c
/* Drain packets from a host peer receive queue, delivering locally and forwarding to send ring. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void WmTransport_DrainPeerQueue(WmTransportCpp *wm, RingBuf *peer_queue)
{
    for (;;) {
        void *packet = RingBuf_ReadPacket(peer_queue);

        if (peer_queue->overflow_err) {
            wm->Disconnect();
            return;
        }
        if (!packet)
            return;
        NetBase_DeliverPacket(wm, packet);
        RingBuf_WritePacket(&wm->send_ring, packet);
    }
}

#ifdef __cplusplus
}
#endif
