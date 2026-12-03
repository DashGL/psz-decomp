// FUN_0202405c - readable. matched: src/arm9/FUN_0202405c.c
/* Clear the owning thread pointer on the current thread's CPS socket. */
#include "psz_nns_arm_v3.h"

void CPS_SocRelease(void)
{
    CpsSoc *soc = g_OsThreadInfo.current->cps_soc;

    if (soc)
        soc->thread = 0;
}
