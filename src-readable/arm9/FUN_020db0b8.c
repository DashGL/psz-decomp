// FUN_020db0b8 - readable. matched: src/arm9/FUN_020db0b8.c
/* Insert a newly discovered access point into the candidate table or update an existing entry matching its BSSID. */
#include "psz_upper_v9.h"

s32 DwcAc_InsertOrUpdateAp(s32 ap_type, const DwcAcBssEntry *bss, s32 channel, DwcAcWork *work)
{
    s32 slot_idx = -1;
    s32 idx = 0;
    u8 total = work->found_ap_count;
    if (UPPER9_TO_S32(total) > 0) {
        const u8 *bssid_ptr = work->bss_entries[0].bssid;
        do {
            if (bss->bssid[0] == bssid_ptr[0] &&
                bss->bssid[1] == bssid_ptr[1] &&
                bss->bssid[2] == bssid_ptr[2] &&
                bss->bssid[3] == bssid_ptr[3] &&
                bss->bssid[4] == bssid_ptr[4] &&
                bss->bssid[5] == bssid_ptr[5]) {
                slot_idx = idx;
                break;
            }
            idx++;
            bssid_ptr += DWC_AC_BSS_ENTRY_SIZE;
        } while (idx < total);
    }
    if (slot_idx == -1) {
        DwcAc_AppendNewAp(UPPER9_TO_U8(ap_type), bss, channel, work);
        if (work->found_ap_count < DWC_AC_MAX_AP_LIST)
            work->found_ap_count++;
        slot_idx = DWC_AC_MAX_AP_LIST;
    } else
        DwcAc_UpdateExistingAp(slot_idx, bss, channel, work);
    return slot_idx;
}
