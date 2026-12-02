// FUN_02084c0c - readable. matched: src/arm9/FUN_02084c0c.c
/* Return 1 when GameConfig is in local wireless multiplayer mode, else 0. */
#include <psz_save.h>

u32 GameConfig_IsLocalMulti(GameConfig *cfg)
{
    if (cfg->mode == GAME_MODE_LOCAL_MULTI)
        return 1;
    return 0;
}
