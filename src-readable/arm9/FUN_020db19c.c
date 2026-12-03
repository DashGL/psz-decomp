// FUN_020db19c - readable. matched: src/arm9/FUN_020db19c.c
/* Update a scanned AP slot's link score if improved and copy its 192-byte BSS descriptor. */
#include "psz_upper_v8.h"

void DwcAc_UpdateScannedAp(s32 slot_idx, DwcAcBeaconDesc *beacon, u8 channel, DwcAcScanWork *scan)
{
    DwcAcScanFlagEntry *flag_slot = &scan->scan_flags[slot_idx];
    u8 *bss_dst = scan->ap_bss[slot_idx].bss_data;
    u32 score = UPPER8_AC_RSSI_SCORE(beacon);
    u8 score_byte = UPPER8_TO_U8(score);
    if (score_byte > flag_slot->link_level) {
        flag_slot->link_level = score_byte;
        flag_slot->channel = channel;
    }
    Upper8_MiCpuCopy32(beacon, bss_dst, DWC_AC_BSS_DESC_SIZE);
}
