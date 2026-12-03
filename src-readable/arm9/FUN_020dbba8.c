// FUN_020dbba8 - readable. matched: src/arm9/FUN_020dbba8.c
/* Mark untested scanned AP slots and return how many eligible candidates remain. */
#include "psz_upper_v8.h"

u8 DwcAc_CountUntestedAps(DwcAcScanWorkBits *scan)
{
    s32 idx;
    u8 untested = 0;
    for (idx = 0; idx < scan->ap_count; ++idx) {
        if (scan->scan_flags[idx].info == 0 && scan->ap_channels[idx].channel_plus1 - 1 != scan->scan_flags[idx].channel) {
            scan->scan_flags[idx].checked = 0;
            untested++;
        } else
            scan->scan_flags[idx].checked = 1;
    }
    return untested;
}
