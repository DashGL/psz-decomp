// FUN_02028ae4 - readable. matched: src/arm9/FUN_02028ae4.c
/* Temporarily switch the current thread to the configured SSL priority and return its old priority. */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslEnterPriority(void)
{
    CpsOsThread *cur_thread;
    s32 prev_prio;

    if (g_CpsSslGlobalCfg.thread_priority >= CPS_SSL_MAX_THREAD_PRIO)
        return -1;
    cur_thread = g_OsThreadInfoD.current;
    prev_prio = OS_GetThreadPriority(cur_thread);
    OS_SetThreadPriority(cur_thread, g_CpsSslGlobalCfg.thread_priority);
    return prev_prio;
}
