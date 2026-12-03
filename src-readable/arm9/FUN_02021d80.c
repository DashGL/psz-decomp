// FUN_02021d80 - readable. matched: src/arm9/FUN_02021d80.c
/* Prepend an Ethernet header (ARP-resolved unicast or IPv4 multicast MAC) and transmit frame. */
#include "psz_nns_arm_v4.h"

void CPSi_SendEthernetFrame(void *payload_buf, s32 payload_len, const void *extra_buf, s32 extra_len, u32 dst_ip, u16 ethertype)
{
    *NNS4_U16_PTR(NNS4_PTR_SUB(payload_buf, CPS_ETH_TYPE_BACK)) = NNS4_SWAP16_U(ethertype);
    if (!CPSi_IsMulticastIp4(dst_ip)) {
        u32 next_hop = CPSi_ResolveNextHopIp4(dst_ip);
        void *dst_mac;

        if (!next_hop)
            return;
        dst_mac = CPSi_LookupArpCache(next_hop);
        if (!dst_mac)
            dst_mac = CPSi_ResolveArpWait4(next_hop);
        if (!dst_mac)
            return;
        MI_CpuCopy8(dst_mac, NNS4_PTR_SUB(payload_buf, CPS_ETH_HDR_BYTES), CPS_ETH_MAC_BYTES);
    } else {
        NNS4_ETH_DST_BYTE(payload_buf, 0) = CPS_ETH_MULTICAST_OUI0;
        NNS4_ETH_DST_BYTE(payload_buf, 1) = CPS_ETH_MULTICAST_OUI1;
        NNS4_ETH_DST_BYTE(payload_buf, 2) = CPS_ETH_MULTICAST_OUI2;
        NNS4_ETH_DST_BYTE(payload_buf, 3) = NNS4_IP_MULTICAST_BYTE3(dst_ip);
        NNS4_ETH_DST_BYTE(payload_buf, 4) = NNS4_U32_BYTE1(dst_ip);
        NNS4_ETH_DST_BYTE(payload_buf, 5) = NNS4_U32_BYTE0(dst_ip);
    }
    MI_CpuCopy8(g_CpsLocalMac, NNS4_PTR_SUB(payload_buf, CPS_ETH_SRC_MAC_BACK), CPS_ETH_MAC_BYTES);
    CPSi_SendLinkFrame4(NNS4_PTR_SUB(payload_buf, CPS_ETH_HDR_BYTES), payload_len + CPS_ETH_HDR_BYTES, extra_buf, extra_len);
}
