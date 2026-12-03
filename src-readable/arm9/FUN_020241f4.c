// FUN_020241f4 - readable. matched: src/arm9/FUN_020241f4.c
/* Close the current thread's CPS socket, sending an SSL close alert first when SSL is active. */
#include "psz_nns_arm_v3.h"

void CPS_SocClose(void)
{
    CpsSoc *soc = g_OsThreadInfoD.current->cps_soc;

    if (!soc)
        return;
    if (soc->is_ssl)
        CPSi_SslClose(soc);
    CPSi_TcpClose(soc);
}
