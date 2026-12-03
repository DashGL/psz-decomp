// FUN_020daa78 - readable. matched: src/arm9/FUN_020daa78.c
/* Store an optional 10-byte AP key and option flag in DWC AC work and start connecting. */
#include "psz_upper_v5.h"

s32 DwcAc_StartConnect(s32 connect_mode, s32 connect_flag, s32 connect_opt, const void *ap_key, s32 option_flag)
{
    DwcAcWork *ac_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    if (ap_key)
        Upper5_MiCpuCopy8(ap_key, ac_work->ap_key, DWC_AC_AP_KEY_LEN);
    else
        Upper5_MiCpuFill8(ac_work->ap_key, 0, DWC_AC_AP_KEY_LEN);
    ac_work->option_flag = option_flag;
    return DwcAc_StartConnectInternal(connect_mode, connect_flag, connect_opt);
}
