// FUN_020228a0 - readable. matched: src/arm9/FUN_020228a0.c
/* Deliver an incoming ICMP echo reply payload to the matching ping-mode CPS socket. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleIcmpEchoReply(const CpsIpv4Hdr4 *ip_hdr, const CpsIcmpHdr4 *icmp_hdr, s32 icmp_len)
{
    CpsSoc4 *soc;
    OSIntrMode irq_state = OS_DisableInterrupts();
    CpsOsThread4 *thread = g_OsThreadInfo4.list;

    while (thread) {
        soc = thread->cps_soc;
        if (soc && soc->owner_thread) {
            if (soc->state == CPS_UDP_STATE_PING_V4 &&
                icmp_hdr->ident == NNS4_U16(NNS4_U32(soc->owner_thread)) &&
                soc->local_port == icmp_hdr->seq_num &&
                !soc->rcvbuf_len) {
                if (soc->remote_ip == NNS4_READ_BE32_U16PAIR_U(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo)) {
                    u32 cap_len = soc->rcvbuf_size;
                    u32 payload_len = icmp_len - CPS_ICMP_HDR_LEN;

                    if (payload_len > cap_len)
                        soc->rcvbuf_len = cap_len;
                    else
                        soc->rcvbuf_len = payload_len;
                    MI_CpuCopy8(icmp_hdr->payload, soc->rcvbuf_data, soc->rcvbuf_len);
                    if (soc->block_type == CPS_BLOCK_UDP_READ_V4) {
                        soc->block_type = CPS_BLOCK_NONE_V4;
                        OS_WakeupThreadDirect4(soc->owner_thread);
                    }
                    break;
                }
            }
        }
        thread = thread->next;
    }
    OS_RestoreInterrupts(irq_state);
}
