// FUN_020db2f8 - readable. matched: src/arm9/FUN_020db2f8.c
/* Dispatch DWC AC scan steps 7 and 8 with the scan work buffer, passing other states through. */
#include "psz_upper_v5.h"

s32 DwcAc_ProcessScanStep(void)
{
    s32 status = DwcAc_GetStatus();
    void *scan_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    switch (status) {
    case DWC_AC_STATE_CONNECT_STEP7:
        status = DwcAc_ScanStep7(scan_work);
        break;
    case DWC_AC_STATE_CONNECT_STEP8:
        status = DwcAc_ScanStep8(scan_work);
        break;
    }
    return status;
}
