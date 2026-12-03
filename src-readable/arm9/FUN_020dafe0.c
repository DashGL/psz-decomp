// FUN_020dafe0 - readable. matched: src/arm9/FUN_020dafe0.c
/* Match a beacon SSID against special AP profiles or a table of configured AP entries. */
#include "psz_upper_v8.h"

s32 DwcAc_MatchApInTable(const DwcAcBeaconDesc *beacon, s32 table_count, const DwcAcApTableEntry *entry)
{
    s32 idx;
    if (beacon->ssid_len == DWC_AC_SSID_MAX_LEN) {
        s32 special = DwcAc_MatchSpecialApType(beacon);
        if (special > 0)
            return special;
    }
    idx = 0;
    if (table_count > 0) {
        u16 ssid_len = beacon->ssid_len;
        const char *ssid = beacon->ssid;
        do {
            if (UPPER8_TO_U8(ssid_len) == entry->ssid_len && Upper8_StrNCmp(ssid, entry->ssid, ssid_len) == 0)
                return entry->ap_type;
            idx++;
            entry++;
        } while (idx < table_count);
    }
    return -1;
}
