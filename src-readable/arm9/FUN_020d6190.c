// FUN_020d6190 - readable. matched: src/arm9/FUN_020d6190.c
/* Handle a peer NATNeg connect-ping packet, advancing the negotiator to connected state once both sides hear each other. */
#include "psz_upper_v9.h"

void NatNeg_ProcessPingPkt(NatNegNegotiator *neg, const NatNegPacket *pkt, const NatNegSockAddr *from_addr)
{
    u16 raw_port;
    if (neg->state < NN_STATE_CONNECTING)
        return;
    neg->guessed_ip = from_addr->ip;
    raw_port = from_addr->port;
    neg->guessed_port = UPPER9_BSWAP16(raw_port);
    neg->got_remote_data = 1;
    if (!pkt->body.connect.got_data) {
        NatNeg_SendPingPacket(neg);
        return;
    }
    if (neg->state == NN_STATE_CONNECTING) {
        if (!neg->send_got_remote_data)
            NatNeg_SendPingPacket(neg);
        neg->state = NN_STATE_CONNECTED;
        neg->retry_time = Gs_CurrentTime() + NN_IDLE_TIMEOUT_MS;
        return;
    }
    if (!pkt->body.connect.finished)
        NatNeg_SendPingPacket(neg);
}
