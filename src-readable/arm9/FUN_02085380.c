// FUN_02085380 - readable. matched: src/arm9/FUN_02085380.c
/* Initialize a 12-byte party sync network packet (group 2, subtype 9) and default payload fields. */
#include <psz_gameplay_v2.h>

PartySyncPacket *PartyPacket_InitSync(PartySyncPacket *pkt)
{
    Gp2_NetPacketInitHeader(pkt);
    Gp2_NetPacketSetMeta(pkt, PARTY_PKT_GROUP, PARTY_PKT_SUBTYPE, PARTY_PKT_SIZE);
    pkt->field_a = 0;
    pkt->field_b = 0;
    pkt->field_c = 1;
    pkt->field_d = -1;
    return pkt;
}
