// FUN_02023140 - readable. matched: src/arm9/FUN_02023140.c
/* Complete a client TCP handshake on SYN-ACK, parsing options and waking the waiting thread. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleTcpSynAck(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len)
{
    CpsSoc4 *soc = CPSi_FindTcpSocket4(ip_hdr, tcp_hdr);

    if (!soc || soc->state != CPS_TCP_STATE_SYN_SENT_V4) {
        CPSi_SendTcpReset(ip_hdr, tcp_hdr, seg_len, 0);
        return;
    }
    OS_YieldThread4();
    soc->rcv_nxt = NNS4_READ_BE32_U16PAIR_U(tcp_hdr->seq_hi, tcp_hdr->seq_lo) + 1;
    soc->snd_una = NNS4_READ_BE32_U16PAIR_U(tcp_hdr->ack_hi, tcp_hdr->ack_lo);
    soc->peer_window = NNS4_SWAP16_U(tcp_hdr->window);
    CPSi_ParseTcpOptions4(tcp_hdr, soc);
    CPSi_SendTcpAck4(soc, 0);
    soc->state = CPS_TCP_STATE_ESTABLISHED_V4;
    if (soc->block_type == CPS_BLOCK_TCP_CONNECT_V4) {
        soc->block_type = CPS_BLOCK_NONE_V4;
        OS_WakeupThreadDirect4(soc->owner_thread);
    }
}
