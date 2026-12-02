// FUN_020bad70 - readable. matched: src/arm9/FUN_020bad70.c
/* Push incoming wireless peer payload into the appropriate ring queue or handle peer disconnect. */
#include <psz_engine_ext.h>

void WirelessTransport_DispatchPeerData(WirelessTransport *transport, s32 peer_idx,
                                        void *payload, s32 byte_len)
{
    switch (transport->state) {
    case WM_TRANSPORT_PARENT:
        if (payload) {
            if (!RingBuf_PushPacket(transport->peer_queues[peer_idx - 1], payload, byte_len))
                transport->state = WM_TRANSPORT_ERROR;
        } else {
            transport->peer_flags[peer_idx] = 0;
            Wireless_SendMemberList(transport);
        }
        break;
    case WM_TRANSPORT_CHILD:
        if (payload) {
            if (!RingBuf_PushPacket(transport->peer_queues[0], payload, byte_len))
                transport->state = WM_TRANSPORT_ERROR;
        } else
            transport->state = WM_TRANSPORT_ERROR;
        break;
    }
}
