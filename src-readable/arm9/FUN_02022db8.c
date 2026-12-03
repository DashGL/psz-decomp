// FUN_02022db8 - readable. matched: src/arm9/FUN_02022db8.c
/* Populate the static reset socket from an incoming TCP header and transmit a RST or RST-ACK. */
#include "psz_nns_arm_v4.h"

void CPSi_SendTcpReset(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len, s32 opt_flag)
{
    CpsSoc4 *reset_soc = &g_CpsResetSoc;

    MI_CpuFill8(reset_soc, 0, CPS_TCP_SOC_STRUCT_SIZE);
    g_CpsResetSocAlias.local_port = NNS4_SWAP16_S(tcp_hdr->dst_port);
    g_CpsResetSocAlias.remote_port = NNS4_SWAP16_S(tcp_hdr->src_port);
    g_CpsState4.reset_soc_remote_ip = NNS4_READ_BE32_PAIR_RAW(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo);
    if (tcp_hdr->flags & CPS_TCP_FLAG_ACK) {
        reset_soc->snd_nxt = NNS4_READ_BE32_PAIR_RAW(tcp_hdr->ack_hi, tcp_hdr->ack_lo);
        CPSi_SendTcpControlOrArp4(reset_soc, CPS_TCP_FLAG_RST, opt_flag);
    } else {
        reset_soc->snd_nxt = 0;
        reset_soc->rcv_nxt = seg_len + NNS4_READ_BE32_PAIR_RAW(tcp_hdr->seq_hi, tcp_hdr->seq_lo);
        if (tcp_hdr->flags & CPS_TCP_FLAG_SYN_FIN_MASK)
            reset_soc->rcv_nxt += 1;
        CPSi_SendTcpControlOrArp4(reset_soc, CPS_TCP_FLAG_RST_ACK, opt_flag);
    }
}
