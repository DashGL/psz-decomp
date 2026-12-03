// FUN_020daab8 - readable. matched: src/arm9/FUN_020daab8.c
/* Configure manual AP SSID and WEP key/mode in the DWC AC scan work structure. */
#include "psz_upper_v8.h"

void DwcAc_SetManualApConfig(const u8 *ssid, const void *wep_key, s32 wep_mode)
{
    s32 idx;
    DwcAcScanWork *scan = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    scan->mode_byte = (scan->mode_byte & ~0xf) | 1;
    Upper8_MiCpuFill8(scan, 0, DWC_AC_MANUAL_CFG_SIZE);
    for (idx = 0; idx < DWC_AC_SSID_MAX_LEN; idx++) {
        if (ssid[idx] == 0)
            break;
        scan->manual_ssid[idx] = ssid[idx];
    }
    if (!wep_key || !wep_mode)
        scan->manual_wep_mode &= ~3;
    else {
        s32 key_len;
        if (wep_mode == 1)
            key_len = DWC_AC_WEP_KEY_40_LEN;
        else if (wep_mode == 2)
            key_len = DWC_AC_WEP_KEY_104_LEN;
        else
            key_len = DWC_AC_WEP_KEY_128_LEN;
        Upper8_MiCpuCopy8(wep_key, scan->manual_wep_key, key_len);
        scan->manual_wep_mode = (scan->manual_wep_mode & ~3) | (UPPER8_TO_U8(wep_mode) & 3);
    }
}
