// FUN_02024028 - readable. matched: src/arm9/FUN_02024028.c
/* Claim the current thread's CPS socket and reset its state and receive cursors. */
#include "psz_nns_arm_v3.h"

void CPS_SocReset(void)
{
    CpsOsThread *cur_thread = g_OsThreadInfo.current;
    CpsSoc *soc = cur_thread->cps_soc;

    if (soc) {
        soc->thread = cur_thread;
        soc->state = CPS_TCP_STATE_CLOSED;
        soc->rcvbuf_len = 0;
        soc->pending_len = 0;
        soc->option_val = 0;
    }
}
