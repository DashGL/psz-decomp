// FUN_02085fe0 - readable. matched: src/arm9/FUN_02085fe0.c
/* Build and send a 12-byte group-8 subtype-2 party network address packet for a member slot. */
#include <psz_gameplay_v4.h>

void PartyNet_SendMemberAddrPkt(s32 slot_id, void *addr_desc)
{
    PartyAddrPacket pkt;

    Gp4_NetPktInit(&pkt);
    Gp4_NetAddrClear(&pkt.addr_payload);
    Gp4_NetPktSetHeader(&pkt, PARTY_NET_PKT_GROUP, PARTY_NET_PKT_SUBTYPE_ADDR, PARTY_NET_PKT_SIZE_ADDR);
    pkt.slot_id = PARTY_NET_SLOT_NONE;
    pkt.slot_id = slot_id;
    Gp4_CopyNetAddrPayload(&pkt.addr_payload, addr_desc);
    Gp4_NetSendPacket(&pkt);
}
