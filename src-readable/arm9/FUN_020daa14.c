// FUN_020daa14 - readable. matched: src/arm9/FUN_020daa14.c
/* Copy the 10-byte AP key info out of the active DWC AC work block when connected. */
#include "psz_upper_v5.h"

s32 DwcAc_GetApInfo(void *out_key)
{
    s32 copied = 0;
    u8 status = DwcAc_GetStatus();
    if (status >= DWC_AC_STATE_CONNECTED_MIN && status <= DWC_AC_STATE_CONNECTED_MAX) {
        DwcAcWork *ac_work = g_DwcAcWorkPtrs[3];
        if (ac_work->ap_type == DWC_AC_AP_TYPE_A || ac_work->ap_type == DWC_AC_AP_TYPE_B) {
            Upper5_MiCpuCopy8(ac_work->ap_key, out_key, DWC_AC_AP_KEY_LEN);
            copied = 1;
        }
    }
    return copied;
}
