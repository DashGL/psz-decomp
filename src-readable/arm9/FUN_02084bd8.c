// FUN_02084bd8 - readable. matched: src/arm9/FUN_02084bd8.c
/* Set the GameConfig sub-mode field. */
#include <psz_save.h>

void GameConfig_SetSubMode(GameConfig *cfg, s32 sub_mode)
{
    cfg->sub_mode = sub_mode;
}
