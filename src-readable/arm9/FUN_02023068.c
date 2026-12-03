// FUN_02023068 - readable. matched: src/arm9/FUN_02023068.c
/* Handle an incoming TCP SYN by validating the IP pair and matching a listening socket. */
#include "psz_nns_arm_v4.h"

void CPSi_ProcessTcpSyn(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len)
{
    CpsSoc4 *listener;

    if (!CPSi_IsValidIpPair4(NNS4_READ_BE32_PAIR_RAW(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo),
                             NNS4_READ_BE32_PAIR_RAW(ip_hdr->dst_ip_hi, ip_hdr->dst_ip_lo)))
        return;
    if (CPSi_HandleTcpSyn4(ip_hdr, tcp_hdr, seg_len))
        return;
    listener = CPSi_FindListeningTcpSocket(ip_hdr, tcp_hdr);
    if (listener) {
        CPSi_AcceptTcpSyn4(ip_hdr, tcp_hdr, listener);
        return;
    }
    OS_YieldThread4();
    listener = CPSi_FindListeningTcpSocket(ip_hdr, tcp_hdr);
    if (!listener)
        return;
    CPSi_AcceptTcpSyn4(ip_hdr, tcp_hdr, listener);
}
