// FUN_020db9d4 - readable. matched: src/arm9/FUN_020db9d4.c
/* Return 8 if the scan mode allows FREESPOT and the beacon SSID starts with FREESPOT. */
#include "psz_upper_v5.h"

s32 DwcAc_CheckFreespotSsid(DwcAcBeaconInfo *beacon)
{
    DwcAcScanWork *scan_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    if ((scan_work->mode == DWC_AC_FREESPOT_MODE_A || scan_work->mode == DWC_AC_FREESPOT_MODE_B) &&
        !Upper5_StrNCmp(beacon->ssid, g_DwcAcFreespotPrefix, DWC_AC_FREESPOT_PREFIX_LEN))
        return DWC_AC_FREESPOT_PREFIX_LEN;
    return 0;
}
