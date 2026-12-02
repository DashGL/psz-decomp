// FUN_020c0bc4 - readable. matched: src/arm9/FUN_020c0bc4.c
/* Clear all 64 12-byte DWC friend key records in the global Wi-Fi friend roster. */
#include <psz_engine.h>

void WifiRoster_ClearAllFriendKeys(void)
{
    s32 idx;

    for (idx = 0; idx < WIFI_FRIEND_KEY_COUNT; idx++)
        DWC_ClearFriendKey(&g_WifiFriendKeys[idx]);
}
