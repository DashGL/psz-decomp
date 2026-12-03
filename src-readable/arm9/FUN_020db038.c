// FUN_020db038 - readable. matched: src/arm9/FUN_020db038.c
/* Match a beacon SSID against special AP profiles or the scanned AP slots in DwcAcScanWork. */
#include "psz_upper_v8.h"

s32 DwcAc_MatchApInScanList(const DwcAcBeaconDesc *beacon, DwcAcScanWork *scan)
{
    s32 idx;
    s32 total;
    if (beacon->ssid_len == DWC_AC_SSID_MAX_LEN) {
        s32 special = DwcAc_MatchSpecialApType(beacon);
        if (special > 0)
            return special;
    }
    idx = 0;
    total = scan->ap_count;
    if (total > 0) {
        DwcAcScanWork *scan_view = scan;
        char *slot_ssid = UPPER8_AC_AP_FIRST_SSID(scan);
        u16 ssid_len = beacon->ssid_len;
        const char *ssid = beacon->ssid;
        do {
            if (ssid_len == UPPER8_AC_AP_SSID_LEN(scan_view) && Upper8_StrNCmp(ssid, slot_ssid, ssid_len) == 0)
                return scan->scan_flags[idx].ap_index;
            idx++;
            scan_view = UPPER8_AC_AP_NEXT_VIEW(scan_view);
            slot_ssid += DWC_AC_BSS_DESC_SIZE;
        } while (idx < total);
    }
    return -1;
}
