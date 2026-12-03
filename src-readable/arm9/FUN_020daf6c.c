// FUN_020daf6c - readable. matched: src/arm9/FUN_020daf6c.c
/* Identify whether a 32-byte-SSID beacon matches a supported Hotspot or Freespot access point. */
#include "psz_upper_v8.h"

s32 DwcAc_MatchSpecialApType(const DwcAcBeaconDesc *beacon)
{
    DwcAcScanWorkBits *scan = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    if ((scan->mode == 0 || scan->mode == 4) && UPPER8_TO_U8((beacon->capability >> 4) & 1) == 1) {
        if (DwcAc_MatchHotspotSsid(beacon->ssid) == 1)
            return DWC_AC_AP_HOTSPOT_TYPE;
    }
    if ((scan->mode == 0 || scan->mode == 5) && UPPER8_TO_U8((beacon->capability >> 4) & 1) == 1) {
        if (DwcAc_MatchFreespotSsid(beacon->ssid) == 1)
            return DWC_AC_AP_FREESPOT_TYPE;
    }
    return -1;
}
