// FUN_0202361c - readable. matched: src/arm9/FUN_0202361c.c
/* Handle an incoming TCP RST packet: close the matching socket and wake any blocked waiter. */
#include "psz_nns_arm_v3.h"

void CPSi_HandleTcpReset(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr)
{
    CpsSoc *soc = CPSi_FindTcpSocket(ip_hdr, tcp_hdr);

    if (!soc)
        return;
    OS_YieldThread();
    soc->state = CPS_TCP_STATE_CLOSED;
    if (NNS3_U32(soc->block_type - 1) <= 1) {
        soc->block_type = CPS_BLOCK_NONE;
        OS_WakeupThreadDirect(soc->thread);
    }
}
