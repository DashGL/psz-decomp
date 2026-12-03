// FUN_02023658 - readable. matched: src/arm9/FUN_02023658.c
/* Verify an incoming TCP segment checksum and dispatch it by its control flag bits. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleTcpPacket(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len)
{
    if (CPSi_VerifyPseudoHeaderChecksum4(tcp_hdr, seg_len, ip_hdr, CPS_IPV4_PROTO_TCP))
        return;
    seg_len -= NNS4_CPS_TCP_HDR_LEN(tcp_hdr->data_off);
    switch (tcp_hdr->flags & CPS_TCP_FLAG_CTRL_MASK) {
    case CPS_TCP_FLAG_SYN:
        if (tcp_hdr->flags & CPS_TCP_FLAG_PSH_URG_MASK)
            return;
        CPSi_ProcessTcpSyn(ip_hdr, tcp_hdr, seg_len);
        return;
    case CPS_TCP_FLAG_SYN_ACK:
        if (tcp_hdr->flags & CPS_TCP_FLAG_PSH_URG_MASK)
            return;
        CPSi_HandleTcpSynAck(ip_hdr, tcp_hdr, seg_len);
        return;
    case CPS_TCP_FLAG_ACK:
    case CPS_TCP_FLAG_FIN_ACK:
        CPSi_HandleTcpDataAck4(ip_hdr, tcp_hdr, seg_len);
        return;
    case CPS_TCP_FLAG_FIN:
        CPSi_HandleTcpFin(ip_hdr, tcp_hdr, seg_len);
        return;
    default:
        if (tcp_hdr->flags & CPS_TCP_FLAG_RST) {
            CPSi_HandleTcpReset4(ip_hdr, tcp_hdr);
            return;
        }
        CPSi_SendTcpReset(ip_hdr, tcp_hdr, seg_len, 0);
        return;
    }
}
