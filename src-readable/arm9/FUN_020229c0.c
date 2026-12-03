// FUN_020229c0 - readable. matched: src/arm9/FUN_020229c0.c
/* Validate an incoming ICMP packet's checksum and IP pair, then dispatch echo replies/requests. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleIcmpPacket(const CpsIpv4Hdr4 *ip_hdr, CpsIcmpHdr4 *icmp_hdr, s32 icmp_len)
{
    if (CPSi_CalcIpChecksum4(icmp_hdr, icmp_len) != CPS_CHECKSUM_VALID)
        return;
    {
        u16 dst_lo = ip_hdr->dst_ip_lo;
        u16 dst_hi = ip_hdr->dst_ip_hi;
        u16 src_lo = ip_hdr->src_ip_lo;
        u16 src_hi = ip_hdr->src_ip_hi;
        u16 host_dst_hi = NNS4_SWAP16_U(dst_hi);
        u16 host_src_hi = NNS4_SWAP16_U(src_hi);
        u16 host_src_lo = NNS4_SWAP16_U(src_lo);
        u16 host_dst_lo = NNS4_SWAP16_U(dst_lo);

        if (!CPSi_IsValidIpPair4((host_src_hi << 16) | host_src_lo, (host_dst_hi << 16) | host_dst_lo))
            return;
    }
    switch (icmp_hdr->type) {
    case CPS_ICMP_TYPE_ECHO_REPLY:
        CPSi_HandleIcmpEchoReply(ip_hdr, icmp_hdr, icmp_len);
        break;
    case CPS_ICMP_TYPE_ECHO_REQ:
        CPSi_HandleIcmpEchoRequest(ip_hdr, icmp_hdr, icmp_len);
        break;
    }
}
