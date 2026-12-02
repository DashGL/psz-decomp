// FUN_020c1298 - readable. matched: src/arm9/FUN_020c1298.c
/* Poll Wi-Fi save-sync state; on error, store primary and secondary status codes and return 1. */
#include <psz_engine_ext.h>

s32 WifiSaveSync_PollError(s32 *out_primary, s32 *out_secondary)
{
    s32 has_error = 0;

    switch (g_WifiSaveSyncState.secondary_status) {
    case WIFI_SAVE_SYNC_IDLE: {
        s32 ready = 0;
        s32 primary = g_WifiSaveSyncState.primary_status;

        if (primary != WIFI_SAVE_SYNC_IDLE && primary != WIFI_SAVE_SYNC_BUSY)
            ready = 1;
        if (ready == 1) {
            if (!SaveSync_QueryStatus(1, g_WifiSaveSyncTarget, &g_WifiSaveSyncState.secondary_status))
                has_error = 1;
        }
        break;
    }
    case WIFI_SAVE_SYNC_BUSY:
        break;
    default:
        has_error = 1;
        break;
    }
    if (has_error == 1) {
        *out_primary = g_WifiSaveSyncState.primary_status;
        *out_secondary = g_WifiSaveSyncState.secondary_status;
        return 1;
    }
    return 0;
}
