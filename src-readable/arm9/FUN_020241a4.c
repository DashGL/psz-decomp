// FUN_020241a4 - readable. matched: src/arm9/FUN_020241a4.c
/* Initiate a TCP connection close by sending FIN+ACK or ACK depending on current state. */
#include "psz_nns_arm_v3.h"

void CPSi_TcpClose(CpsSoc *soc)
{
    u8 state;

    OS_YieldThread();
    state = soc->state;
    if (NNS3_CPS_STATE_IN_SYN_OR_EST(state)) {
        CPSi_SendTcpFinAck(soc, CPS_TCP_ACK_REASON_FIN);
        soc->state = CPS_TCP_STATE_FIN_WAIT;
        return;
    }
    if (state)
        CPSi_SendTcpAck(soc, CPS_TCP_ACK_REASON_CLOSE);
}
