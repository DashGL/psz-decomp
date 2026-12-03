// FUN_02021070 - readable. matched: src/arm9/FUN_02021070.c
/* Yield the current thread or sleep for the configured CPS polling interval. */
#include "psz_nns_arm_v3.h"

void CPSi_YieldOrSleep(void)
{
    s32 sleep_ms = g_CpsState.yield_sleep_ms;

    if (!sleep_ms)
        OS_YieldThread();
    else
        OS_Sleep(sleep_ms);
}
