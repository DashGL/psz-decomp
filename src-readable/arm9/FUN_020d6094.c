// FUN_020d6094 - readable. matched: src/arm9/FUN_020d6094.c
/* Transmit a NATNeg connect-acknowledgment packet back to the matchup server address. */
#include "psz_upper_v9.h"

void NatNeg_SendConnectAck(NatNegNegotiator *neg, const NatNegSockAddr *from_addr)
{
    NatNegPacket pkt;
    __memcpy(pkt.magic, g_NatNegMagicBytes, NN_MAGIC_LEN);
    pkt.version = NN_PROTO_VERSION;
    pkt.packet_type = NN_PKT_CONNECT_ACK;
    pkt.cookie = UPPER9_BSWAP32_BYTE(neg->cookie);
    pkt.body.report.client_index = UPPER9_TO_U8(neg->client_index);
    NatNeg_SendPacket(neg->negotiate_sock, from_addr->ip, UPPER9_BSWAP16(from_addr->port), &pkt, NN_PKT_ACK_SIZE);
}
