// FUN_02022678 - readable. matched: src/arm9/FUN_02022678.c
/* Process an incoming ARP packet: update cache, reply to requests for us, or flag IP conflict. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleArpPacket(CpsArpPayload4 *arp_pkt, u32 pkt_len)
{
    u16 oper_host;
    u32 sender_ip;
    s32 from_self, for_self;

    if (pkt_len < CPS_ARP_PKT_MIN_LEN)
        return;
    if (!CPSi_CompareMacAddr4(arp_pkt->sender_mac, g_CpsLocalMac) || !NNS4_VOLATILE_U32(g_CpsState4.my_ip))
        return;
    if (!(arp_pkt->htype == CPS_ARP_HTYPE_ETH_BE && arp_pkt->ptype == CPS_ARP_PTYPE_IPV4_BE &&
          arp_pkt->hlen_plen == CPS_ARP_HLEN_PLEN_BE))
        return;
    oper_host = NNS4_SWAP16_S(arp_pkt->oper);
    if (oper_host != CPS_ARP_OP_REQUEST && oper_host != CPS_ARP_OP_REPLY)
        return;
    sender_ip = NNS4_READ_BE32_PAIR_RAW(arp_pkt->sender_ip_hi, arp_pkt->sender_ip_lo);
    from_self = (sender_ip == g_CpsState4.my_ip);
    for_self = (g_CpsState4.my_ip == NNS4_READ_BE32_PAIR_RAW(arp_pkt->target_ip_hi, arp_pkt->target_ip_lo));
    if (!from_self)
        CPSi_UpdateArpCache(arp_pkt->sender_mac, sender_ip, for_self);
    if (oper_host == CPS_ARP_OP_REQUEST && for_self)
        CPSi_SendArpReply(arp_pkt);
    else if (oper_host == CPS_ARP_OP_REPLY && for_self && from_self)
        g_CpsState4.ip_conflict_flag = 1;
}
