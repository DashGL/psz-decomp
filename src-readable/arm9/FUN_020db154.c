// FUN_020db154 - readable. matched: src/arm9/FUN_020db154.c
/* Save a fallback AP candidate's metadata, link score, and 192-byte BSS descriptor. */
#include "psz_upper_v8.h"

void DwcAc_StoreFallbackAp(u8 ap_index, DwcAcBeaconDesc *beacon, u8 channel, DwcAcScanWork *scan)
{
    DwcAcScanFlagEntry *flag_slot = &scan->fallback_flag;
    u8 *bss_dst = scan->fallback_bss;
    u32 score;
    flag_slot->ap_index = ap_index;
    score = UPPER8_AC_RSSI_SCORE(beacon);
    flag_slot->link_level = UPPER8_TO_U8(score);
    flag_slot->channel = channel;
    Upper8_MiCpuCopy32(beacon, bss_dst, DWC_AC_BSS_DESC_SIZE);
}
