// FUN_02084bf8 - readable. matched: src/arm9/FUN_02084bf8.c
/* Return 1 when GameConfig is in local or Wi-Fi multiplayer mode, else 0. */
#include <psz_save.h>

u32 GameConfig_IsMultiPlay(GameConfig *cfg)
{
    u32 is_multi = 1;

    if (cfg->mode != GAME_MODE_LOCAL_MULTI && cfg->mode != GAME_MODE_WIFI)
        is_multi = 0;
    return is_multi;
}
