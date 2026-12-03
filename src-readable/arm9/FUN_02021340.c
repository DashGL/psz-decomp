// FUN_02021340 - readable. matched: src/arm9/FUN_02021340.c
/* Stop CPS RX/TX threads and reset IP configuration and RX ring buffer pointers. */
#include "psz_nns_arm_v3.h"

void CPS_Cleanup(void)
{
    CPS_TryCleanup();
    OS_JoinThread(g_CpsRxThread);
    OS_DestroyThread(g_CpsTxThread);
    g_CpsState.rx_thread = 0;
    CPSi_ClearIpConfig(0);
    g_CpsState.rx_buf_base = 0;
    g_CpsState.rx_buf_size = 0;
}
