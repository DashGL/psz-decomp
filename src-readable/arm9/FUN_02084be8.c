// FUN_02084be8 - readable. matched: src/arm9/FUN_02084be8.c
/* Return 1 when GameConfig is in single-player mode, else 0. */
#include <psz_save.h>

u32 GameConfig_IsSinglePlay(GameConfig *cfg)
{
    if (cfg->mode == GAME_MODE_SINGLE)
        return 1;
    return 0;
}
