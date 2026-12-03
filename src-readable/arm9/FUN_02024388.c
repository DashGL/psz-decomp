// FUN_02024388 - readable. matched: src/arm9/FUN_02024388.c
/* Read buffered data from the current thread's CPS socket via UDP, SSL, or plain TCP. */
#include "psz_nns_arm_v3.h"

u8 *CPS_SocRead(s32 *out_len)
{
    CpsSoc *soc = g_OsThreadInfo.current->cps_soc;

    if (soc) {
        if (NNS3_CPS_STATE_IS_UDP(soc->state))
            return CPSi_UdpReadWait(out_len, soc);
        if (soc->is_ssl)
            return CPSi_SslReadWait(out_len, soc);
        return CPSi_TcpReadWait(out_len, soc);
    }
    *out_len = 0;
    return 0;
}
