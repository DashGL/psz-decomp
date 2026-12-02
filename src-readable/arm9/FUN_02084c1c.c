// FUN_02084c1c - readable. matched: src/arm9/FUN_02084c1c.c
/* Return 1 when GameConfig is in Wi-Fi multiplayer mode, else 0. */
#include <psz_save.h>

u32 GameConfig_IsWifiMulti(GameConfig *cfg)
{
    if (cfg->mode == GAME_MODE_WIFI)
        return 1;
    return 0;
}
