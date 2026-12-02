// FUN_02084c4c - readable. matched: src/arm9/FUN_02084c4c.c
/* Return 1 when GameConfig is in Wi-Fi mode and the link state is disconnected. */
#include <psz_save.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 GameConfig_IsWifiDisconnected(GameConfig *cfg)
{
    s32 is_wifi = PSZ_BOOL_INT(cfg->mode == GAME_MODE_WIFI);

    if (is_wifi && cfg->link_state == GAME_LINK_DISCONNECTED)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
