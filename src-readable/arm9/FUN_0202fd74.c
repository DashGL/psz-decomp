// FUN_0202fd74 - readable. matched: src/arm9/FUN_0202fd74.c
/* One-time initialize the WCM DCF packet state counters and synchronization mutex. */
#include <psz_nns_arm_v2.h>

void WCMi_DcfInit(void)
{
    if (g_WcmDcfState.initialized)
        return;
    g_WcmDcfState.initialized = 1;
    g_WcmDcfState.pending_flag = 0;
    g_WcmDcfState.tx_count = 0;
    g_WcmDcfState.rx_count = 0;
    OS_InitMutex(&g_WcmDcfMutex);
}
