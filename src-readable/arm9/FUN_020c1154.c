// FUN_020c1154 - readable. matched: src/arm9/FUN_020c1154.c
/* Return the target_ordinal-th valid Wi-Fi friend record across the 64 roster slots, else NULL. */
#include <psz_engine_ext.h>

WifiFriendRecord *WifiRoster_GetActiveRecordByOrdinal(s32 target_ordinal)
{
    s32 valid_seen = 0;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < WIFI_ROSTER_CAPACITY; slot_idx++) {
        if (DWC_IsValidFriendKey(&g_WifiFriendTable.slots[slot_idx]) == WIFI_ROSTER_SLOT_VALID) {
            if (valid_seen == target_ordinal)
                return &g_WifiFriendTable.recs[slot_idx];
            valid_seen++;
        }
    }
    return 0;
}
