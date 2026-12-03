// FUN_020db3f0 - readable. matched: src/arm9/FUN_020db3f0.c
/* Poll WCM connection status, retry with alternate auth mode on failure, or advance to net setup when linked. */
#include "psz_upper_v9.h"

s32 DwcAc_PollWcmConnect(DwcAcWork *work)
{
    s32 wcm_phase = Upper9_WcmGetPhase();
    DwcAcBssEntry *bss = &work->bss_entries[work->cur_ap_idx];
    if (wcm_phase == DWC_AC_WCM_PHASE_IDLE) {
        s32 auth_opt = DwcAc_GetWcmAuthOption(work);
        u8 attempt;
        work->retry_step++;
        attempt = work->retry_step;
        if (attempt > DWC_AC_CONNECT_MAX_TRIES) {
            work->retry_step = 0;
            work->ap_status[work->cur_ap_idx].connect_err = 1;
            return DWC_AC_STATE_DISCONNECT;
        }
        if (attempt != 1) {
            u8 reason = work->connect_fail_reason;
            if (reason == 1)
                work->auth_scan.raw &= ~0xc;
            else if (reason == 2) {
                work->retry_step = 0;
                work->ap_status[work->cur_ap_idx].connect_err = 3;
                return DWC_AC_STATE_DISCONNECT;
            } else if (reason == 3) {
                work->retry_step = 0;
                work->ap_status[work->cur_ap_idx].connect_err = 4;
                return DWC_AC_STATE_DISCONNECT;
            } else if (attempt == DWC_AC_CONNECT_MAX_TRIES)
                work->auth_scan.raw &= ~0xc;
        }
        Upper9_WcmConnectAsync(bss, work->wep_info, DwcAc_GetWcmBaseOption(work) | auth_opt);
    } else if (wcm_phase == DWC_AC_WCM_PHASE_DCF) {
        work->retry_step = 0;
        work->scan_start_tick = Upper9_OsGetTick();
        return DWC_AC_STATE_NET_START;
    }
    return DWC_AC_STATE_CONNECT_WAIT;
}
