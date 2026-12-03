// FUN_020dc3d4 - readable. matched: src/arm9/FUN_020dc3d4.c
/* Prepare WCM connection parameters for the chosen AP slot and start async WCM connect. */
#include "psz_upper_v5.h"

s32 DwcAc_StartApConnect(s32 ap_slot)
{
    void *ac_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    void *wcm_buf = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WCM);
    DwcAc_PrepareConnectParams(ac_work, ap_slot, wcm_buf);
    g_DwcAcConnectStage = DWC_AC_AP_CONNECT_STATUS_CODE;
    if (Upper5_WcmConnectAsync(wcm_buf)) {
        DwcAc_SetErrorAndStatus(DWC_AC_ERR_CONNECT_START);
        return DWC_AC_STATE_CONNECT_ERR;
    }
    return DWC_AC_STATE_CONNECT_WAIT;
}
