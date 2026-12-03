// FUN_02022a90 - readable. matched: src/arm9/FUN_02022a90.c
/* Locate a listening TCP socket matching the incoming segment's ports and source IP. */
#include "psz_nns_arm_v4.h"

CpsSoc4 *CPSi_FindListeningTcpSocket(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr)
{
    CpsSoc4 *soc;
    CpsOsThread4 *thread;

    for (thread = g_OsThreadInfo4.list; thread; thread = thread->next) {
        soc = thread->cps_soc;
        if (soc && soc->owner_thread && soc->state == CPS_TCP_STATE_LISTEN_V4) {
            if (soc->local_port == NNS4_SWAP16_S(tcp_hdr->dst_port)) {
                u16 peer_port = soc->remote_port;

                if (!peer_port || peer_port == NNS4_SWAP16_S(tcp_hdr->src_port)) {
                    u32 peer_ip = soc->remote_ip;

                    if (!peer_ip || peer_ip == NNS4_READ_BE32_U16PAIR(ip_hdr->src_ip_hi, ip_hdr->src_ip_lo))
                        return soc;
                }
            }
        }
    }
    return 0;
}
