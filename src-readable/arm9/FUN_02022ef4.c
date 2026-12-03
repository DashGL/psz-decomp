// FUN_02022ef4 - readable. matched: src/arm9/FUN_02022ef4.c
/* Accept an incoming TCP SYN: transition socket to SYN_RCVD, record peer info, and send SYN+ACK. */
#include "psz_nns_arm_v3.h"

void CPSi_AcceptTcpSyn(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr, CpsSoc *soc)
{
    soc->state = CPS_TCP_STATE_SYN_RCVD;
    soc->timer_tick = NNS3_TICK_TO_CPS_TIME_U32(OS_GetTick());
    soc->local_ip = NNS3_READ_BE32_PAIR(ip_hdr->dst_ip_hi, ip_hdr->dst_ip_lo);
    soc->remote_port = NNS3_SWAP16(tcp_hdr->src_port);
    soc->remote_ip = NNS3_READ_BE32_PAIR(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo);
    soc->rcv_nxt = NNS3_READ_BE32_PAIR(tcp_hdr->seq_hi, tcp_hdr->seq_lo) + 1;
    CPSi_ParseTcpOptions(NNS3_PTR(tcp_hdr), soc);
    CPSi_SendTcpControlOrArp(soc, CPS_TCP_FLAG_SYN_ACK, 0);
}
