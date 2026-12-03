// FUN_02022d1c - readable. matched: src/arm9/FUN_02022d1c.c
/* Send a TCP control segment if the route's ARP entry is cached, else initiate ARP resolution. */
#include "psz_nns_arm_v3.h"

void CPSi_SendTcpControlOrArp(CpsSoc *soc, s32 tcp_flags, s32 opt_flag)
{
    if (CPSi_HasArpForRoute(soc->remote_ip) || NNS3_PTR(g_OsThreadInfo.current) != NNS3_PTR(g_CpsTxThreadDat))
        CPSi_TransmitTcpSegment(0, 0, soc, tcp_flags, opt_flag);
    else
        CPSi_SendArpRequest(CPSi_ResolveNextHopIp(soc->remote_ip));
}
