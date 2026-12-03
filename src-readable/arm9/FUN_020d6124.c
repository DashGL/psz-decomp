// FUN_020d6124 - readable. matched: src/arm9/FUN_020d6124.c
/* Process a NATNeg connect packet from the matchup server, storing the peer endpoint or reporting errors. */
#include "psz_upper_v9.h"

void NatNeg_ProcessConnectPkt(NatNegNegotiator *neg, const NatNegPacket *pkt, const NatNegSockAddr *from_addr)
{
    u8 err_code;
    u16 raw_port;
    if (!pkt->body.connect.finished)
        NatNeg_SendConnectAck(neg, from_addr);
    if (neg->state >= NN_STATE_CONNECTING)
        return;
    err_code = pkt->body.connect.finished;
    if (err_code) {
        s32 result = NN_CONNECT_ERR_UNKNOWN;
        if (err_code == NN_CONNECT_ERR_DEADBEAT)
            result = NN_CONNECT_ERR_DEADBEAT;
        else if (err_code == NN_CONNECT_ERR_INCOMPATIBLE)
            result = NN_CONNECT_ERR_INCOMPATIBLE;
        NatNeg_StartReport(neg, result, NN_SOCK_INVALID, 0);
        return;
    }
    neg->guessed_ip = pkt->body.connect.remote_ip;
    raw_port = pkt->body.connect.remote_port;
    neg->guessed_port = UPPER9_BSWAP16(raw_port);
    neg->retry_count = 0;
    neg->state = NN_STATE_CONNECTING;
    neg->progress_cb(NN_STATE_CONNECTING, neg->user_data);
    NatNeg_SendPingPacket(neg);
}
