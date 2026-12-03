// FUN_02022fe0 - readable. matched: src/arm9/FUN_02022fe0.c
/* Handle an incoming TCP SYN packet by accepting on a listening socket or replying with RST. */
#include "psz_nns_arm_v3.h"

s32 CPSi_HandleTcpSyn(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr, s32 seg_len)
{
    CpsSoc *soc = CPSi_FindTcpSocket(ip_hdr, tcp_hdr);

    if (soc) {
        u8 state = soc->state;
        if (state == CPS_TCP_STATE_LISTEN)
            CPSi_AcceptTcpSyn(ip_hdr, tcp_hdr, soc);
        else if (NNS3_CPS_STATE_IN_SYN_OR_EST(state)) {
            soc->snd_nxt--;
            CPSi_AcceptTcpSyn(ip_hdr, tcp_hdr, soc);
        } else
            CPSi_SendTcpReset(ip_hdr, tcp_hdr, seg_len, 0);
        return 1;
    }
    return 0;
}
