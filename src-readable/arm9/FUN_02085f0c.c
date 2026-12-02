// FUN_02085f0c - readable. matched: src/arm9/FUN_02085f0c.c
/* Pack and send a 144-byte player profile and equipment sync packet (group 8, sub 0). */
#include <psz_gameplay_v5.h>

#pragma opt_dead_assignments off

void PartyNet_SendProfilePacket(void *profile_src, void *equip_a_src, void *equip_b_src, s32 *metric_ptr, s32 flag_val)
{
    PartyProfilePacket pkt;

    NetPacket_InitHeader(&pkt);
    CharName_Init(pkt.profile_head);
    CharName_Init(pkt.profile_body);
    pkt.metric_val = 0;
    NetPacket_SetMeta(&pkt, PARTY_NET_PKT_GROUP, 0, PARTY_NET_PROFILE_SIZE);
    CharProfile_InitSummary(pkt.profile_head);
    EquipSlot_Init(pkt.equip_a);
    EquipSlot_Init(pkt.equip_b);
    pkt.sender_slot = -1;
    pkt.flag_byte = 0;
    pkt._pad8f = 0;
    CharProfile_PackSummary(pkt.profile_head, profile_src);
    EquipSlot_Pack(pkt.equip_a, equip_a_src);
    EquipSlot_Pack(pkt.equip_b, equip_b_src);
    pkt.metric_val = *metric_ptr;
    pkt.sender_slot = NetSession_GetLocalSlot();
    pkt.flag_byte = GP5_AS_U8(flag_val);
    NetTransport_SendPacket(&pkt);
}
