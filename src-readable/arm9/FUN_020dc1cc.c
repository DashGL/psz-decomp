// FUN_020dc1cc - readable. matched: src/arm9/FUN_020dc1cc.c
/* Pick the strongest untried candidate AP that meets the RSSI threshold and transition to WCM connect. */
#include "psz_upper_v9.h"

s32 DwcAc_SelectNextCandidateAp(DwcAcWork *work, s32 cur_state)
{
    u8 idx;
    u8 total;
    if (cur_state == DWC_AC_STATE_ERROR_CLEANUP)
        return cur_state;
    idx = 0;
    total = work->found_ap_count;
    for (; idx < total; idx++) {
        if (!work->ap_status[idx].connect_err)
            break;
    }
    if (cur_state == DWC_AC_STATE_SCAN_DONE) {
        if (total == idx) {
            if (!idx)
                DwcAc_SetError(DWC_AC_ERR_NO_AP);
            else
                DwcAc_SetError(DWC_AC_ERR_ALL_AP_FAILED);
            return DWC_AC_STATE_ERROR_CLEANUP;
        }
    } else {
        if (!total)
            return cur_state;
        if (total == idx)
            return cur_state;
        if (work->ap_status[idx].rssi_score < DWC_AC_MIN_RSSI_SCORE)
            return cur_state;
    }
    work->cur_ap_idx = idx;
    if (Upper9_WcmEndSearchAsync() != 1) {
        work->next_state = UPPER9_TO_U8(cur_state);
        cur_state = DWC_AC_STATE_CONNECT_INIT;
    }
    return cur_state;
}
