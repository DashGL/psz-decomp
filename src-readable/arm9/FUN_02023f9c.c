// FUN_02023f9c - readable. matched: src/arm9/FUN_02023f9c.c
/* Switch the current thread's CPS socket into open UDP mode and clear its receive count. */
#include "psz_nns_arm_v3.h"

void CPS_SocUse(void)
{
    CpsSoc *soc = g_OsThreadInfo.current->cps_soc;

    if (soc) {
        soc->state = CPS_UDP_STATE_OPEN;
        soc->rcvbuf_len = 0;
    }
}
