// FUN_020dc4ac - readable. matched: src/arm9/FUN_020dc4ac.c
/* Poll DWC NetCheck completion, storing any error code and transitioning to retry or connected. */
#include "psz_upper_v8.h"

s32 DwcAc_PollNetCheck(DwcAcScanWork *scan)
{
    DwcAcWork *work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    s32 nc_res = DwcNetcheck_GetResult();
    if (nc_res) {
        if (work->mapped_ap_index == DwcAc_MapApIndex(scan->ap_index))
            work->netcheck_status = DwcNetcheck_GetErrorCode();
        DwcNetcheck_Cleanup();
        if (nc_res != DWC_AC_NETCHECK_OK_CODE) {
            scan->scan_flags[scan->selected_idx].info = 1;
            return DWC_AC_NETCHECK_OK_CODE;
        }
        return 0xf;
    }
    return 0xe;
}
