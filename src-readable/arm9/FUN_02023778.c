// FUN_02023778 - readable. matched: src/arm9/FUN_02023778.c
/* Verify an incoming UDP datagram's checksum and deliver it to the first matching UDP socket. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleUdpPacket(const CpsIpv4Hdr4 *ip_hdr, const CpsUdpHdr4 *udp_hdr, u32 udp_len)
{
    CpsOsThread4 *thread;
    CpsSoc4 *soc;
    OSIntrMode irq_state;

    if (udp_hdr->checksum && CPSi_VerifyPseudoHeaderChecksum4(udp_hdr, udp_len, ip_hdr, CPS_IPV4_PROTO_UDP))
        return;
    irq_state = OS_DisableInterrupts();
    for (thread = g_OsThreadInfo4Unk.list; thread; thread = thread->next) {
        soc = thread->cps_soc;
        if (!soc || !soc->owner_thread || soc->state != CPS_UDP_STATE_OPEN_V4)
            continue;
        if (soc->local_port != NNS4_SWAP16_U(udp_hdr->dst_port))
            continue;
        if (soc->remote_port && soc->remote_port != NNS4_SWAP16_U(udp_hdr->src_port))
            continue;
        if (soc->remote_ip && soc->remote_ip != CPS_IPV4_BROADCAST_V4 &&
            soc->remote_ip != NNS4_READ_BE32_U16PAIR_U(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo))
            continue;
        soc->local_ip = NNS4_READ_BE32_U16PAIR_U(ip_hdr->dst_ip_hi, ip_hdr->dst_ip_lo);
        if (!soc->remote_ip) {
            soc->remote_ip = NNS4_READ_BE32_U16PAIR_U(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo);
            soc->remote_port = NNS4_SWAP16_U(udp_hdr->src_port);
        }
        if (soc->rcvbuf_len)
            break;
        if (udp_len - CPS_UDP_HDR_LEN > soc->rcvbuf_size)
            soc->rcvbuf_len = soc->rcvbuf_size;
        else
            soc->rcvbuf_len = udp_len - CPS_UDP_HDR_LEN;
        MI_CpuCopy8(udp_hdr->payload, soc->rcvbuf_data, soc->rcvbuf_len);
        if (soc->block_type == CPS_BLOCK_UDP_READ_V4) {
            soc->block_type = CPS_BLOCK_NONE_V4;
            OS_WakeupThreadDirect4(soc->owner_thread);
        } else if (soc->udp_recv_cb) {
            if (soc->udp_recv_cb(soc->rcvbuf_data, soc->rcvbuf_len, soc))
                soc->rcvbuf_len = 0;
        }
        break;
    }
    OS_RestoreInterrupts(irq_state);
}
