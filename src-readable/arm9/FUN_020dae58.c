// FUN_020dae58 - readable. matched: src/arm9/FUN_020dae58.c
/* Process a received Wi-Fi beacon during passive, active, or hotspot scan and update the candidate AP list. */
#include "psz_upper_v9.h"

void DwcAc_OnBeaconReceived(const DwcAcBssEntry *bss)
{
    s32 matched_type = -1;
    DwcAcWork *work = DwcAc_GetWork(DWC_AC_WORK_MASK_SCAN);
    u8 channel;
    ((DwcAcMainFlags *)DwcAc_GetWork(DWC_AC_WORK_MASK_MAIN))->beacon_seen = 1;
    switch (DwcAc_GetState()) {
    case DWC_AC_STATE_SCAN_PASSIVE: {
        u16 ssid_len = bss->ssid_len;
        channel = UPPER9_TO_U8(work->cur_channel);
        if (!ssid_len || !bss->ssid[0])
            DwcAc_MarkChannelSeen(bss->channel);
        else if (ssid_len == 1 && bss->ssid[0] == ' ') {
            DwcAc_MarkChannelSeen(bss->channel);
            matched_type = DwcAc_MatchSsidList(bss, work->target_count, work->scan_targets);
        } else
            matched_type = DwcAc_MatchSsidList(bss, work->target_count, work->scan_targets);
        break;
    }
    case DWC_AC_STATE_SCAN_ACTIVE:
        channel = UPPER9_TO_U8(work->bss_entries[work->cur_scan_idx].channel - 1);
        matched_type = DwcAc_MatchActiveBss(bss, work);
        if (matched_type >= 0)
            work->ap_status[work->cur_scan_idx].flags.raw |= DWC_AC_SCAN_FLAG_SCANNED;
        break;
    case DWC_AC_STATE_SCAN_HOTSPOT:
        channel = UPPER9_TO_U8(work->cur_channel);
        matched_type = DwcAc_MatchSsidList(bss, 1, &work->scan_targets[work->cur_scan_idx]);
        if (matched_type >= 0)
            work->scan_targets[work->cur_scan_idx].flags.nib.lo = 1;
        break;
    default:
        return;
    }
    if (matched_type >= 0)
        DwcAc_SortApByRssi(DwcAc_InsertOrUpdateAp(matched_type, bss, channel, work), work);
}
