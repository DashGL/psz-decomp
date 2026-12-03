// FUN_020db958 - readable. matched: src/arm9/FUN_020db958.c
/* Prepare the DWC AC scan target table for passive, active, or hotspot scanning and return the target count. */
#include "psz_upper_v9.h"

s32 DwcAc_SetupScanTargets(s32 phase)
{
    DwcAcWork *work = DwcAc_GetWork(DWC_AC_WORK_MASK_SCAN);
    switch (phase) {
    case 0:
        Upper9_CpuFill32(0, work->scan_targets, DWC_AC_SCAN_TARGETS_SIZE);
        work->target_count = DwcAc_CollectPassiveTargets(work);
        break;
    case 1:
        work->target_count = DwcAc_CountActiveTargets(work);
        work->cur_scan_idx = DwcAc_FindFirstActiveTarget(work);
        break;
    case 2:
        Upper9_CpuFill32(0, work->scan_targets, DWC_AC_SCAN_TARGETS_SIZE);
        work->cur_scan_idx = 0;
        work->target_count = DwcAc_CollectHotspotTargets(work);
        break;
    }
    return work->target_count;
}
