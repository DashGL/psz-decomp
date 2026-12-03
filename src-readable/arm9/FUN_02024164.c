// FUN_02024164 - readable. matched: src/arm9/FUN_02024164.c
/* Connect the current thread's CPS socket via SSL handshake or plain TCP connect. */
#include "psz_nns_arm_v3.h"

s32 CPS_SocConnect(void)
{
    CpsSoc *soc = g_OsThreadInfoD.current->cps_soc;

    if (soc) {
        if (soc->is_ssl)
            return CPSi_SslConnect(soc);
        return CPSi_TcpConnect(soc);
    }
    return 1;
}
