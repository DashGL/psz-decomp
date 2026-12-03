// FUN_020db4e0 - readable. matched: src/arm9/FUN_020db4e0.c
/* Match the current DWC Auto-Connect scanned AP entry against saved AP profiles, iterating multi-matches across calls. */
#include "psz_arm9_final_d.h"

u8 FdDwcAc_MatchScanEntry(FdDwcAcWork *work)
{
    FdDwcAcScanEntry *entry = &work->entries[work->cur_entry_idx];
    int match_id = 0;
    int idx, found_cnt;

    if (work->pending_multi == 0) {
        found_cnt = 0;
        if (entry->ssid_len == 0x20) {
            match_id = FdDwcAc_MatchWep32(entry);
            if (match_id > 0)
                found_cnt++;
            else
                match_id = 0;
        } else if (entry->ssid_len == 8) {
            match_id = FdDwcAc_MatchOpen8(entry);
            if (match_id)
                found_cnt++;
            else
                match_id = 0;
        }
        for (idx = 0; idx < work->item_count; idx++) {
            if (entry->ssid_len == work->items[idx].ssid_len &&
                !crt_memcmp(entry->ssid_data, work->items[idx].ssid, entry->ssid_len)) {
                if (found_cnt == 0)
                    match_id = work->items[idx].ap_id;
                else {
                    work->items[idx].hi4 = 1;
                    work->pending_multi = 1;
                }
                found_cnt++;
            }
        }
    } else {
        idx = 0;
        found_cnt = 0;
        for (; idx < work->item_count; idx++) {
            if (work->items[idx].hi4 == 1) {
                if (found_cnt == 0) {
                    work->items[idx].hi4 = 0;
                    match_id = work->items[idx].ap_id;
                }
                found_cnt++;
            }
        }
        if (found_cnt == 1)
            work->pending_multi = 0;
    }
    return FD_AS_U8(match_id);
}
