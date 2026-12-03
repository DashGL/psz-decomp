// FUN_020d62b0 - readable. matched: src/arm9/FUN_020d62b0.c
/* Validate an incoming NATNeg UDP packet, look up its negotiator by cookie, and route by packet type. */
#include "psz_upper_v9.h"

void NatNeg_ProcessIncomingData(const u8 *raw_pkt, s32 raw_len, const NatNegSockAddr *from_addr)
{
    NatNegPacket pkt;
    if (!NatNeg_CheckPacketHeader(raw_pkt, raw_len, from_addr))
        return;
    {
        u8 pkt_type = raw_pkt[7];
        if (pkt_type == NN_PKT_CONNECT || pkt_type == NN_PKT_CONNECT_PING) {
            u32 raw_cookie;
            NatNegNegotiator *neg;
            if (raw_len < NN_PKT_PING_SIZE)
                return;
            UPPER9_COPY_POD(NatNegPkt20, &pkt, raw_pkt);
            raw_cookie = pkt.cookie;
            neg = NatNeg_FindByCookie(UPPER9_BSWAP32_STD(raw_cookie));
            if (!neg)
                return;
            if (pkt_type == NN_PKT_CONNECT) {
                NatNeg_ProcessConnectPkt(neg, &pkt, from_addr);
                return;
            }
            NatNeg_ProcessPingPkt(neg, &pkt, from_addr);
            return;
        }
        if (raw_len >= NN_PKT_ACK_SIZE) {
            u32 raw_cookie;
            NatNegNegotiator *neg;
            UPPER9_COPY_POD(NatNegPkt21, &pkt, raw_pkt);
            raw_cookie = pkt.cookie;
            neg = NatNeg_FindByCookie(UPPER9_BSWAP32_STD(raw_cookie));
            if (neg)
                NatNeg_ProcessInitOrReportPkt(neg, &pkt, from_addr);
        }
    }
}
