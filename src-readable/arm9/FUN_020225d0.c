// FUN_020225d0 - readable. matched: src/arm9/FUN_020225d0.c
/* Rewrite an incoming ARP request in place into an Ethernet ARP reply and transmit it. */
#include "psz_nns_arm_v4.h"

s32 CPSi_SendArpReply(CpsArpPayload4 *arp_pkt)
{
    u16 ip_hi;
    u16 ip_lo;

    arp_pkt->oper = CPS_ARP_OP_REPLY_BE;
    MI_CpuCopy8(arp_pkt->sender_mac, arp_pkt->target_mac, CPS_ARP_MAC_ADDR_LEN);
    MI_CpuCopy8(g_CpsLocalMac, arp_pkt->sender_mac, CPS_ETH_MAC_BYTES);
    ip_hi = NNS4_HI16(g_CpsState4.my_ip);
    arp_pkt->sender_ip_hi = NNS4_SWAP16_S(ip_hi);
    ip_lo = NNS4_LO16(g_CpsState4.my_ip);
    arp_pkt->sender_ip_lo = NNS4_SWAP16_S(ip_lo);
    MI_CpuCopy8(arp_pkt->target_mac, NNS4_PTR_SUB(arp_pkt, CPS_ETH_HDR_BYTES), CPS_ETH_MAC_BYTES);
    MI_CpuCopy8(g_CpsLocalMac, NNS4_PTR_SUB(arp_pkt, CPS_ETH_SRC_MAC_BACK), CPS_ETH_MAC_BYTES);
    return CPSi_SendLinkFrame4(NNS4_PTR_SUB(arp_pkt, CPS_ETH_HDR_BYTES), CPS_ARP_FRAME_LEN, 0, 0);
}
