// FUN_02028b30 - readable. matched: src/arm9/FUN_02028b30.c
/* Restore the current thread's priority if priority is in the valid OS range (0..31). */
#include "psz_nns_arm_v3.h"

void CPSi_SslRestorePriority(u32 priority)
{
    if (priority < CPS_SSL_MAX_THREAD_PRIO)
        OS_SetThreadPriority(g_OsThreadInfoD.current, priority);
}
