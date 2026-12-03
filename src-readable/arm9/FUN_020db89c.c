// FUN_020db89c - readable. matched: src/arm9/FUN_020db89c.c
/* Compute the 5-digit negative DWC connection error code from AC phase, slot, and netcheck status. */
#include "psz_upper_v8.h"

u32 DwcAc_ComputeErrorCode(const DwcAcWork *work)
{
    u32 err_offset = work->error_offset;
    u32 max_phase;
    if (!err_offset)
        err_offset = work->mapped_ap_index;
    max_phase = work->max_phase;
    if (max_phase < 10) {
        u32 slot_info = work->active_slot_info;
        if (slot_info == 3)
            return DWC_AC_ERR_BASE_PHASE_LT10_3 - err_offset;
        if (slot_info == 4)
            return DWC_AC_ERR_BASE_PHASE_LT10_4 - err_offset;
        return DWC_AC_ERR_BASE_PHASE_LT10_OTH - err_offset;
    }
    if (max_phase < 13)
        return DWC_AC_ERR_BASE_PHASE_LT13 - err_offset;
    {
        s32 nc_status = work->netcheck_status;
        if (nc_status == 0)
            return DWC_AC_ERR_BASE_STATUS_0 - err_offset;
        if (nc_status == -1)
            return DWC_AC_ERR_BASE_STATUS_NEG1 - err_offset;
        if (nc_status == -2)
            return DWC_AC_ERR_BASE_STATUS_NEG2 - err_offset;
        if (nc_status == -3)
            return DWC_AC_ERR_BASE_STATUS_NEG3 - err_offset;
        if (nc_status == -4)
            return DWC_AC_ERR_BASE_STATUS_NEG4 - err_offset;
        if (nc_status == -5)
            return DWC_AC_ERR_BASE_STATUS_NEG5 - err_offset;
        if (nc_status == -6)
            return DWC_AC_ERR_BASE_STATUS_NEG6 - err_offset;
        return UPPER8_TO_U32(nc_status);
    }
}
