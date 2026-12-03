// FUN_02021388 - readable. matched: src/arm9/FUN_02021388.c
/* Update the thread priority of both CPS internal TX and RX worker threads. */
#include "psz_nns_arm_v3.h"

void CPS_SetThreadPriority(s32 priority)
{
    g_CpsThreadPriority = priority;
    OS_SetThreadPriority(g_CpsTxThread, NNS3_U32(priority));
    OS_SetThreadPriority(g_CpsRxThread, NNS3_U32(priority));
}
