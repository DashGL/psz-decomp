// FUN_020d61fc - readable. matched: src/arm9/FUN_020d61fc.c
/* Dispatch NATNeg init-ack, ERT test, and report-ack packets to update negotiation state and invoke callbacks. */
#include "psz_upper_v9.h"

void NatNeg_ProcessInitOrReportPkt(NatNegNegotiator *neg, NatNegPacket *pkt, const NatNegSockAddr *from_addr)
{
    switch (pkt->packet_type) {
    case NN_PKT_INIT_ACK:
        if (pkt->body.report.port_type <= NN_MAX_PORT_INDEX) {
            neg->init_acks[pkt->body.report.port_type] = 1;
            if (neg->state == NN_STATE_INIT_SENT && neg->init_acks[1] && neg->init_acks[2] && neg->init_acks[3] &&
                (neg->game_sock == NN_SOCK_INVALID || neg->init_acks[0])) {
                neg->state = NN_STATE_INIT_ACKED;
                neg->retry_time = Gs_CurrentTime() + NN_CONNECT_TIMEOUT_MS;
                neg->progress_cb(neg->state, neg->user_data);
            }
        }
        break;
    case NN_PKT_ERTTEST: {
        u16 raw_port;
        pkt->packet_type = NN_PKT_ERTTEST_ACK;
        raw_port = from_addr->port;
        NatNeg_SendPacket(neg->negotiate_sock, from_addr->ip, UPPER9_BSWAP16(raw_port), pkt, NN_PKT_ACK_SIZE);
        break;
    }
    case NN_PKT_REPORT_ACK:
        neg->state = NN_STATE_REPORT_DONE;
        neg->completed_cb(neg->result, neg->connected_sock, &neg->connected_addr, neg->user_data);
        if (neg->game_sock == NN_SOCK_INVALID)
            neg->negotiate_sock = NN_SOCK_INVALID;
        NatNeg_Cancel(neg->cookie);
        break;
    }
}
