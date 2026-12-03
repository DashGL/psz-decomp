// FUN_020dacb8 - readable. matched: src/arm9/FUN_020dacb8.c
/* Record the current DWC AC state and latch peak progress and selected AP metadata. */
#include "psz_upper_v5.h"

void DwcAc_UpdateState(u8 new_state)
{
    DwcAcWork *ac_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    DwcAcScanWork *scan_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    ac_work->state = new_state;
    if (new_state < DWC_AC_STATE_CONNECTED_MAX && new_state > ac_work->max_state) {
        ac_work->max_state = new_state;
        if (new_state > DWC_AC_STATE_CONNECT_STEP7) {
            ac_work->mapped_ap_index = DwcAc_MapApIndex(scan_work->ap_index);
            ac_work->active_slot_info = scan_work->scan_flags[scan_work->selected_idx].info;
        }
    }
}
