// FUN_020c0be4 - readable. matched: src/arm9/FUN_020c0be4.c
/* Initialize global DWC user data with the PSZ game code if the stored record is invalid. */
#include <psz_engine.h>

void WifiRoster_EnsureUserData(void)
{
    if (!DWC_CheckUserData(&g_WifiUserData)) {
        void *user_data = &g_WifiUserData;
        u32 game_code = Wifi_GetGameCode();

        DWC_CreateUserData(user_data, game_code);
        DWC_CheckHasProfile(user_data);
    }
}
