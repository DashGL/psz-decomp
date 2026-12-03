// FUN_020dba0c - readable. matched: src/arm9/FUN_020dba0c.c
/* Build the scan AP list and append a synthetic FREESPOT SSID entry when mode permits. */
#include "psz_upper_v5.h"

s32 DwcAc_AppendFreespotEntry(DwcAcScanWork *scan_work)
{
    s32 ap_count;
    DwcAcApEntry *entry = scan_work->ap_entries;
    ap_count = DwcAc_BuildApList(scan_work);
    entry += ap_count;
    u32 mode = scan_work->mode;
    if (mode == DWC_AC_FREESPOT_MODE_A || mode == DWC_AC_FREESPOT_MODE_B) {
        Upper5_MiCpuCopy8(g_DwcAcFreespotPrefix, entry->ssid, DWC_AC_FREESPOT_PREFIX_LEN);
        entry->ssid_len = DWC_AC_FREESPOT_PREFIX_LEN;
        entry->ssid_len_b = DWC_AC_FREESPOT_PREFIX_LEN;
        ap_count = UPPER5_TO_U8(ap_count + 1);
    }
    return ap_count;
}
