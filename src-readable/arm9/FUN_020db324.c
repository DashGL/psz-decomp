// FUN_020db324 - readable. matched: src/arm9/FUN_020db324.c
/* Build WEP credentials for the selected candidate AP, validate privacy capability, and arm WCM connect. */
#include "psz_upper_v9.h"

s32 DwcAc_PrepareWepAndConnect(DwcAcWork *work)
{
    DwcAcBssEntry *bss = &work->bss_entries[work->cur_ap_idx];
    work->active_ap_type = DwcAc_SelectApType(work);
    MI_CpuFill8(work->wep_info, 0, DWC_AC_WEP_INFO_SIZE);
    if (DwcAc_BuildWepKey(work, work->active_ap_type, work->wep_info)) {
        work->auth_scan.raw = UPPER9_TO_U8((work->auth_scan.raw & ~0xc) | 4);
        if (!((bss->capa_info >> 4) & 1)) {
            work->ap_status[work->cur_ap_idx].connect_err = 3;
            return DWC_AC_STATE_DISCONNECT;
        }
        if (work->active_ap_type == 6 && !bss->ssid[9]) {
            work->ap_status[work->cur_ap_idx].connect_err = 3;
            return DWC_AC_STATE_DISCONNECT;
        }
    } else {
        work->auth_scan.raw &= ~0xc;
        if (((bss->capa_info >> 4) & 1) == 1) {
            work->ap_status[work->cur_ap_idx].connect_err = 3;
            return DWC_AC_STATE_DISCONNECT;
        }
    }
    work->retry_step = 0;
    work->connect_fail_reason = 0;
    return DWC_AC_STATE_CONNECT_WAIT;
}
