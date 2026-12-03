// FUN_020e9d50 - readable. matched: src/arm9/FUN_020e9d50.c
/* Parse a reliable transport header packet and advance the slot's receive state. */
#include "psz_upper_v6.h"

void DwcTransport_HandleHeaderPacket(s32 peer_aid, const void *packet_data, s32 packet_len)
{
    DwcTransportConn *slot = &g_DwcTransportCtrl->connections[peer_aid];
    slot->prev_recv_state = Upper6_DwcTransport_GetRecvSt(peer_aid);
    {
        s32 hdr_type = Upper6_DwcTransport_ParseHdr(packet_data);
        switch (hdr_type) {
        case 0:
            break;
        case 1:
            if (packet_len != DWC_TRANSPORT_HDR_BYTES)
                return;
            {
                s32 hdr_words[2];
                MI_CpuCopy8(packet_data, hdr_words, DWC_TRANSPORT_HDR_BYTES);
                slot->recv_total = hdr_words[0];
                slot->recv_cur = 0;
                if (slot->recv_buf && slot->recv_buf_size >= slot->recv_total)
                    slot->recv_state = DWC_TRANSPORT_RECV_BODY;
                else
                    slot->recv_state = DWC_TRANSPORT_RECV_DISCARD;
            }
            break;
        case 2:
        case 3:
        case 4:
            slot->recv_state = DWC_TRANSPORT_RECV_SYS;
            break;
        }
        slot->recv_header_type = hdr_type;
    }
}
