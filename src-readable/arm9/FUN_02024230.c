// FUN_02024230 - readable. matched: src/arm9/FUN_02024230.c
/* Clean up SSL state and wait with timeout until the current thread's socket closes. */
#include "psz_nns_arm_v3.h"

void CPS_SocShutdownWait(void)
{
    CpsSoc *soc = g_OsThreadInfo.current->cps_soc;
    s32 start_tick;

    if (!soc)
        return;
    if (soc->is_ssl)
        CPSi_SslShutdownCleanup(soc);
    start_tick = NNS3_TICK_TO_CPS_TIME(OS_GetTick());
    while (g_CpsStateDat.link_is_up_fn() && soc->state &&
           NNS3_TICK_TO_CPS_TIME(OS_GetTick()) - start_tick < CPS_SHUTDOWN_TIMEOUT_TICKS)
        CPSi_YieldOrSleep();
    soc->state = CPS_TCP_STATE_CLOSED;
}
