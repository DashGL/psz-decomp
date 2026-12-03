// FUN_020dba54 - readable. matched: src/arm9/FUN_020dba54.c
/* Populate scan targets with configured user SSIDs followed by enabled built-in Nintendo Wi-Fi hotspot SSIDs. */
#include "psz_upper_v9.h"

u8 DwcAc_CollectHotspotTargets(DwcAcWork *work)
{
    u8 total;
    DwcAcScanTarget *target = work->scan_targets;
    total = DwcAc_CollectUserTargets(work);
    target += total;
    if (work->option.filt.ap_filter == 0 || work->option.filt.ap_filter == 4) {
        Upper9_CpuCopy8(g_DwcAcHotspotSsid1, target->ssid, DWC_AC_HOTSPOT_SSID_LEN);
        target->ssid_len = DWC_AC_HOTSPOT_SSID_LEN;
        target->ap_type = 6;
        total++;
        target++;
    }
    if (work->option.filt.ap_filter == 0 || work->option.filt.ap_filter == 7) {
        Upper9_CpuCopy8(g_DwcAcHotspotSsid2, target->ssid, DWC_AC_HOTSPOT_SSID_LEN);
        target->ssid_len = DWC_AC_HOTSPOT_SSID_LEN;
        target->ap_type = 9;
        total++;
        target++;
    }
    if (work->option.filt.ap_filter == 0 || work->option.filt.ap_filter == 8) {
        Upper9_CpuCopy8(g_DwcAcHotspotSsid3, target->ssid, DWC_AC_HOTSPOT_FREESPOT_LEN);
        target->ssid_len = DWC_AC_HOTSPOT_FREESPOT_LEN;
        target->ap_type = 0x0a;
        total++;
    }
    return total;
}
