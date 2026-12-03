// FUN_02022c18 - readable. matched: src/arm9/FUN_02022c18.c
/* Search the OS thread list for an active CPS TCP socket matching the packet 4-tuple. */
#include "psz_nns_arm_v3.h"

CpsSoc *CPSi_FindTcpSocket(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr)
{
    CpsSoc *soc;
    CpsOsThread *thread = g_OsThreadInfo.list;

    while (thread) {
        soc = thread->cps_soc;
        if (soc && soc->thread && CPSi_MatchTcpSocket(ip_hdr, tcp_hdr, soc))
            return soc;
        thread = thread->next;
    }
    return 0;
}
