// FUN_020227bc - readable. matched: src/arm9/FUN_020227bc.c
/* Reply to an IPv4 ICMP echo request, issuing an ARP request first if next-hop is uncached. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleIcmpEchoRequest(const CpsIpv4Hdr4 *ip_hdr, CpsIcmpHdr4 *icmp_hdr, s32 icmp_len)
{
    u32 next_hop = CPSi_ResolveNextHopIp4(NNS4_READ_BE32_PAIR_RAW(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo));
    s32 csum;

    if (!next_hop)
        return;
    if (!CPSi_LookupArpCache(next_hop)) {
        CPSi_SendArpRequest(next_hop);
        return;
    }
    icmp_hdr->type = CPS_ICMP_TYPE_ECHO_REPLY;
    icmp_hdr->checksum = 0;
    csum = CPSi_CalcIpChecksum4(icmp_hdr, icmp_len);
    icmp_hdr->checksum = NNS4_SWAP16_S(csum);
    CPSi_SendIpv4Packet(NNS4_U8_PTR(icmp_hdr), icmp_len, 0, 0,
                        NNS4_READ_BE32_PAIR_RAW(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo),
                        CPS_IPV4_PROTO_ICMP);
}
