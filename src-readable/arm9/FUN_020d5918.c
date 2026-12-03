// FUN_020d5918 - readable. matched: src/arm9/FUN_020d5918.c
/* Build and transmit a NATNeg completion report packet to the matchup server. */
#include "psz_upper_v9.h"

void NatNeg_SendReport(NatNegNegotiator *neg)
{
    NatNegPacket pkt;
    __memcpy(pkt.magic, g_NatNegMagicBytes, NN_MAGIC_LEN);
    pkt.version = NN_PROTO_VERSION;
    pkt.packet_type = NN_PKT_REPORT;
    pkt.cookie = UPPER9_BSWAP32_BYTE(neg->cookie);
    pkt.body.report.client_index = UPPER9_TO_U8(neg->client_index);
    pkt.body.report.neg_result = UPPER9_TO_U8(UPPER9_BOOL_SELECT(neg->result == 0));
    pkt.body.report.nat_type = g_NatNegNatState.nat_type;
    pkt.body.report.nat_mapping = g_NatNegGlobals.nat_mapping;
    if (Upper9_StrLen(g_NatNegGameName))
        Upper9_MemCpy(pkt.body.report.game_name, g_NatNegGameName, NN_GAMENAME_COPY_LEN);
    NatNeg_SendPacket(neg->negotiate_sock, g_NatNegGlobals.matchup1_ip, NN_MATCHUP_PORT, &pkt, NN_PKT_REPORT_SIZE);
}
