// FUN_020bae04 - readable. matched: src/arm9/FUN_020bae04.c
/* Drain packets from the client's receive queue, dispatching peer-state control frames separately. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void WmTransport_DrainClientQueue(WmTransportCpp *wm)
{
    RingBuf *host_queue = wm->peer_queues[0];

    for (;;) {
        WmPacketHeader *packet = ENG5_READ_WM_PACKET(host_queue);

        if (host_queue->overflow_err) {
            wm->Disconnect();
            return;
        }
        if (!packet)
            return;
        if (packet->category == WM_CTRL_PKT_CAT && packet->subtype == WM_CTRL_PKT_SUB)
            WmTransport_HandlePeerCtrl(wm, packet);
        else
            NetBase_DeliverPacket(wm, packet);
    }
}

#ifdef __cplusplus
}
#endif
