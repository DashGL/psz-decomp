// FUN_020dbc1c - readable. matched: src/arm9/FUN_020dbc1c.c
/* Return the first unchecked AP slot index in the DWC AC scan table, or 0 if all checked. */
#include "psz_upper_v5.h"

u8 DwcAc_FindUncheckedApIndex(DwcAcScanWork *scan_work)
{
    u8 slot_idx;
    u8 found_idx = 0;
    for (slot_idx = 0; slot_idx < scan_work->ap_count; slot_idx++) {
        if (!scan_work->scan_flags[slot_idx].checked) {
            found_idx = slot_idx;
            break;
        }
    }
    return found_idx;
}
