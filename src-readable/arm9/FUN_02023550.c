// FUN_02023550 - readable. matched: src/arm9/FUN_02023550.c
/* Process an incoming TCP FIN segment according to the matching socket's current state. */
#include "psz_nns_arm_v4.h"

void CPSi_HandleTcpFin(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len)
{
    CpsSoc4 *soc = CPSi_FindTcpSocket4(ip_hdr, tcp_hdr);

    if (!soc)
        return;
    switch (soc->state) {
    case CPS_TCP_STATE_FIN_WAIT1_V4:
        soc->rcv_nxt += 1;
        CPSi_SendTcpAck4(soc, 0);
        soc->state = CPS_TCP_STATE_TIME_WAIT_V4;
        break;
    case CPS_TCP_STATE_FIN_WAIT2_V4:
        soc->rcv_nxt += 1;
        CPSi_SendTcpAck4(soc, 0);
        soc->state = CPS_TCP_STATE_CLOSED_V4;
        if (soc->block_type == CPS_BLOCK_TCP_READ_V4) {
            soc->block_type = CPS_BLOCK_NONE_V4;
            OS_WakeupThreadDirect4(soc->owner_thread);
        }
        break;
    case CPS_TCP_STATE_ESTABLISHED_V4:
        soc->rcv_nxt += 1;
        CPSi_SendTcpFinAck4(soc, 0);
        soc->state = CPS_TCP_STATE_CLOSE_WAIT_V4;
        break;
    default:
        CPSi_SendTcpReset(ip_hdr, tcp_hdr, seg_len, 0);
        break;
    }
}
