// FUN_020dbc54 - readable. matched: src/arm9/FUN_020dbc54.c
/* Step the WCM disconnect/reset phase between candidate AP attempts or transition into error cleanup. */
#include "psz_upper_v9.h"

u32 DwcAc_ProcessDisconnect(void)
{
    DwcAcWork *work = DwcAc_GetWork(DWC_AC_WORK_MASK_SCAN);
    s32 next_state = DWC_AC_STATE_DISCONNECT;
    switch (Upper9_WcmGetPhase()) {
    case DWC_AC_WCM_PHASE_IDLE:
        next_state = work->next_state;
        if (work->option.mode.retry_mode == 1) {
            work->ap_status[work->cur_ap_idx].connect_err = 0;
            next_state = DWC_AC_STATE_CONNECT_INIT;
        } else if (UPPER9_TO_U32(next_state) >= DWC_AC_STATE_SCAN_PASSIVE && UPPER9_TO_U32(next_state) <= DWC_AC_STATE_SCAN_HOTSPOT)
            DwcAc_StartWcmScan(next_state);
        break;
    case DWC_AC_WCM_PHASE_SEARCH:
        Upper9_WcmEndSearchAsync();
        break;
    case DWC_AC_WCM_PHASE_DCF:
        Upper9_WcmDisconnectAsync();
        break;
    case DWC_AC_WCM_PHASE_FATAL:
        Upper9_WcmTerminateAsync();
        DwcAc_SetError(DWC_AC_ERR_WCM_FATAL);
        next_state = DWC_AC_STATE_ERROR_CLEANUP;
        break;
    case DWC_AC_WCM_PHASE_STOPPING:
        DwcAc_SetError(DWC_AC_ERR_NONE);
        next_state = DWC_AC_STATE_ERROR_CLEANUP;
        break;
    }
    return next_state;
}
