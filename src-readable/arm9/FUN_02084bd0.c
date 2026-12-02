// FUN_02084bd0 - readable. matched: src/arm9/FUN_02084bd0.c
/* Set the active GameConfig play mode. */
#include <psz_save.h>

void GameConfig_SetMode(GameConfig *cfg, s32 mode)
{
    cfg->mode = mode;
}
