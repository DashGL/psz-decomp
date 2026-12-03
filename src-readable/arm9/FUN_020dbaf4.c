// FUN_020dbaf4 - readable. matched: src/arm9/FUN_020dbaf4.c
/* Collect non-empty primary and alternate SSIDs from the three user Wi-Fi config slots into scan_targets. */
#include "psz_upper_v9.h"

static inline s32 DwcAc_CopySsidTarget(DwcAcScanTarget *target, const u8 *src, u8 ap_type)
{
    u8 idx;
    for (idx = 0; idx < DWC_AC_MAX_SSID_LEN; idx++) {
        u8 ch = src[idx];
        if (!ch)
            break;
        target->ssid[idx] = ch;
    }
    if (idx) {
        target->ssid_len = idx;
        target->ap_type = ap_type;
        return 1;
    }
    return 0;
}

u8 DwcAc_CollectUserTargets(DwcAcWork *work)
{
    s32 slot_idx;
    u8 total = 0;
    DwcAcConfigSlot *cfg = work->configs;
    DwcAcScanTarget *target = work->scan_targets;
    for (slot_idx = 0; slot_idx < DWC_AC_MAX_CONFIG_SLOTS; slot_idx++, cfg++) {
        u32 filter = work->option.filt.ap_filter;
        if (filter && filter != slot_idx + 1)
            continue;
        if (cfg->slot_state == 0xff)
            continue;
        if (DwcAc_CopySsidTarget(target, cfg->ssid_primary, UPPER9_TO_U8(slot_idx))) {
            total++;
            target++;
        }
        if (cfg->slot_state == 1) {
            if (DwcAc_CopySsidTarget(target, cfg->ssid_alt, UPPER9_TO_U8(slot_idx + DWC_AC_MAX_CONFIG_SLOTS))) {
                total++;
                target++;
            }
        }
    }
    return total;
}
