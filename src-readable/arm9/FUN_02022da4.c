// FUN_02022da4 - readable. matched: src/arm9/FUN_02022da4.c
/* Send a TCP FIN+ACK control segment for the given CPS socket. */
#include "psz_nns_arm_v3.h"

void CPSi_SendTcpFinAck(CpsSoc *soc, u32 opt_flag)
{
    CPSi_SendTcpControlOrArp(soc, CPS_TCP_FLAG_FIN_ACK, NNS3_S32(opt_flag));
}
