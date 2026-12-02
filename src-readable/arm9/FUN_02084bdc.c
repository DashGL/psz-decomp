// FUN_02084bdc - readable. matched: src/arm9/FUN_02084bdc.c
/* Return the GameConfig sub-mode field. */
#include <psz_save.h>

s32 GameConfig_GetSubMode(GameConfig *cfg)
{
    return cfg->sub_mode;
}
