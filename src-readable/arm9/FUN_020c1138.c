// FUN_020c1138 - readable. matched: src/arm9/FUN_020c1138.c
/* Return the indexed 52-byte Wi-Fi friend record for slot_idx in [0, 64), else NULL. */
#include <psz_engine_ext.h>

WifiFriendRecord *WifiRoster_GetRecordByIndex(s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < WIFI_ROSTER_CAPACITY)
        return &g_WifiFriendRecords[slot_idx];
    return 0;
}
