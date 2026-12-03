// FUN_02023c50 - readable. matched: src/arm9/FUN_02023c50.c
/* Validate an incoming IPv4 packet, reassemble fragments, dispatch by protocol, and free if owned. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleIpv4Packet(CpsIpv4Hdr4 *ip_hdr, u32 avail_bytes)
{
    u32 is_owned, hdr_len, payload_len;
    u8 *payload_ptr;

    if (NNS4_READ_BE32_U16PAIR(ip_hdr->dst_ip_hi, ip_hdr->dst_ip_lo) !=
        NNS4_READ_BE32_U16PAIR(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo)) {
        if (!CPSi_IsAcceptedDestIp4(NNS4_READ_BE32_U16PAIR(ip_hdr->dst_ip_hi, ip_hdr->dst_ip_lo)))
            return;
        if (avail_bytes < NNS4_SWAP16_S(ip_hdr->total_len))
            return;
        if (CPSi_CalcIpChecksum4(ip_hdr, NNS4_CPS_IP_HDR_LEN(ip_hdr->ver_ihl)) != CPS_CHECKSUM_VALID)
            return;
        if (g_CpsState4Unk.my_ip == NNS4_READ_BE32_U16PAIR(ip_hdr->dst_ip_hi, ip_hdr->dst_ip_lo))
            CPSi_UpdateArpCache(NNS4_PTR_SUB(ip_hdr, CPS_ETH_SRC_MAC_BACK),
                                NNS4_READ_BE32_U16PAIR(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo), 1);
    }
    ip_hdr = CPSi_ReassembleIpv44(ip_hdr, &is_owned);
    if (!ip_hdr)
        return;
    hdr_len = NNS4_CPS_IP_HDR_LEN(ip_hdr->ver_ihl);
    payload_ptr = NNS4_U8_PTR(ip_hdr) + hdr_len;
    payload_len = NNS4_U32(NNS4_SWAP16_S(ip_hdr->total_len)) - hdr_len;
    if (ip_hdr->protocol == CPS_IPV4_PROTO_UDP)
        CPSi_HandleUdpPacket(ip_hdr, NNS4_PTR(payload_ptr), payload_len);
    else if (g_CpsState4Unk.my_ip) {
        if (ip_hdr->protocol == CPS_IPV4_PROTO_ICMP)
            CPSi_HandleIcmpPacket(ip_hdr, NNS4_PTR(payload_ptr), payload_len);
        else if (ip_hdr->protocol == CPS_IPV4_PROTO_TCP)
            CPSi_HandleTcpPacket(ip_hdr, NNS4_PTR(payload_ptr), payload_len);
    }
    if (is_owned)
        g_CpsState4Unk.free_fn(NNS4_PTR_SUB(ip_hdr, CPS_ETH_HDR_BYTES));
}
