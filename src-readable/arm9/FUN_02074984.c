// FUN_02074984 - readable. matched: src/arm9/FUN_02074984.c
/* Initialize a 12-byte zone card network packet with group/subtype 6 and unset target IDs. */
#include <psz_gameplay_v3.h>

ZoneCardPacket *ZoneCardPacket_Init(ZoneCardPacket *pkt)
{
    Gp3_NetPacketInitHeader(pkt);
    Gp3_NetPacketSetMeta(pkt, ZONE_CARD_PKT_GROUP, ZONE_CARD_PKT_SUBTYPE, ZONE_CARD_PKT_SIZE);
    pkt->target_a = ZONE_CARD_PKT_ID_NONE;
    pkt->target_b = ZONE_CARD_PKT_ID_NONE;
    return pkt;
}
