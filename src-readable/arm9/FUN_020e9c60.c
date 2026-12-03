// FUN_020e9c60 - readable. matched: src/arm9/FUN_020e9c60.c
/* Dispatch an incoming reliable GT2 packet according to the peer's receive state. */
#include "psz_upper_v6.h"

void DwcTransport_OnGt2Received(s32 gt2_conn, const void *packet_data, s32 packet_len)
{
    s32 peer_aid = Upper6_DwcConn_GetAidFromConn(gt2_conn);
    switch (Upper6_DwcTransport_GetRecvSt(peer_aid)) {
    case DWC_TRANSPORT_RECV_NONE: {
        u32 hdr_type = Upper6_DwcTransport_ParseHdr(packet_data);
        if (hdr_type >= 2 && hdr_type <= 4)
            DwcTransport_HandleHeaderPacket(peer_aid, packet_data, packet_len);
        break;
    }
    case DWC_TRANSPORT_RECV_READY:
        DwcTransport_HandleHeaderPacket(peer_aid, packet_data, packet_len);
        break;
    case DWC_TRANSPORT_RECV_BODY:
        DwcTransport_HandleBodyPacket(peer_aid, packet_data, packet_len);
        break;
    case DWC_TRANSPORT_RECV_SYS:
        Upper6_DwcTransport_OnSendDone(peer_aid, packet_data, packet_len);
        break;
    case DWC_TRANSPORT_RECV_DISCARD:
        g_DwcTransportCtrl->connections[peer_aid].recv_state = DWC_TRANSPORT_RECV_READY;
        g_DwcTransportCtrl->connections[peer_aid].recv_cur = 0;
        g_DwcTransportCtrl->connections[peer_aid].recv_total = 0;
        break;
    default:
        Upper6_DwcError_Set(DWC_ERROR_NETWORK, DWC_ECODE_TRANS_RECV_STATE_ERR);
        break;
    }
}
