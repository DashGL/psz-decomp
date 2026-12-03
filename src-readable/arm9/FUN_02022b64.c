// FUN_02022b64 - readable. matched: src/arm9/FUN_02022b64.c
/* Check whether an incoming IPv4/TCP packet matches a non-UDP CPS socket's 4-tuple. */
#include "psz_nns_arm_v3.h"

s32 CPSi_MatchTcpSocket(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr, const CpsSoc *soc)
{
    return (soc->state != CPS_UDP_STATE_OPEN && soc->state != CPS_UDP_STATE_BOUND) &&
           soc->local_port == NNS3_SWAP16(tcp_hdr->dst_port) &&
           soc->remote_port == NNS3_SWAP16(tcp_hdr->src_port) &&
           soc->remote_ip == NNS3_READ_BE32_PAIR(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo);
}
