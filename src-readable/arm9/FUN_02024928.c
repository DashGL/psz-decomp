// FUN_02024928 - readable. matched: src/arm9/FUN_02024928.c
/* Return the number of readable bytes on the current thread's CPS socket, or -1 on EOF. */
#include "psz_nns_arm_v3.h"

s32 CPS_SocGetLength(void)
{
    CpsSoc *soc = g_OsThreadInfo.current->cps_soc;

    if (soc) {
        if (soc->is_ssl)
            return CPSi_SslGetLength(soc);
        {
            s32 avail = soc->rcvbuf_len;
            u8 state;
            if (avail || (state = soc->state) == CPS_TCP_STATE_ESTABLISHED ||
                state == CPS_UDP_STATE_OPEN || state == CPS_UDP_STATE_BOUND)
                return avail;
            return -1;
        }
    }
    return 0;
}
