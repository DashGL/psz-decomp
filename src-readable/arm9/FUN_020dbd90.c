// FUN_020dbd90 - readable. matched: src/arm9/FUN_020dbd90.c
/* Return the channel index (0..12) of the target_rank-th set bit in found_ap_mask, or -1. */
#include "psz_upper_v8.h"

s32 DwcAc_GetNthFoundChannel(s32 target_rank)
{
    u16 mask = ((DwcAcScanWork *)DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN))->found_ap_mask;
    u8 ch_idx;
    u8 seen_bits;
    if (!mask)
        return -1;
    ch_idx = 0;
    seen_bits = 0;
    for (; ch_idx < DWC_AC_CHANNEL_MAX; ch_idx++) {
        if ((1 << ch_idx) & mask) {
            if (seen_bits == target_rank)
                return UPPER8_TO_S8(ch_idx);
            seen_bits++;
        }
    }
    return -1;
}
