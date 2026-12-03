// FUN_020db66c - readable. matched: src/arm9/FUN_020db66c.c
/* Populate a WCM WEP key descriptor from the matching user config slot or hotspot WEP key decoder. */
#include "psz_upper_v9.h"

s32 DwcAc_BuildWepKey(DwcAcWork *work, s32 ap_type, u8 *wep_out)
{
    DwcAcConfigSlot *cfg = work->configs;
    switch (ap_type) {
    case 2:
        cfg++;
    case 1:
        cfg++;
    case 0:
        wep_out[0] = cfg->wep_mode.mode;
        Upper9_CpuCopy8(cfg->wep_key, wep_out + 2, DWC_AC_WEP_KEY128_LEN);
        break;
    case 5:
        cfg++;
    case 4:
        cfg++;
    case 3:
        wep_out[0] = 1;
        Upper9_CpuCopy8(cfg->ao_wep_key, wep_out + 2, DWC_AC_WEP_KEY40_LEN);
        break;
    case 6:
        wep_out[0] = 2;
        DwcAc_DecodeHotspotWepA(work->bss_entries[work->cur_ap_idx].ssid, wep_out + 2);
        break;
    case 7:
        wep_out[0] = 2;
        DwcAc_DecodeHotspotWepB(work->bss_entries[work->cur_ap_idx].ssid, wep_out + 2);
        break;
    case 8:
    case 9:
    default:
        break;
    }
    if (!wep_out[0])
        return 0;
    return 1;
}
