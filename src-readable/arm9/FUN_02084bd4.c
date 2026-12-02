// FUN_02084bd4 - readable. matched: src/arm9/FUN_02084bd4.c
/* Return the active GameConfig play mode. */
#include <psz_save.h>

s32 GameConfig_GetMode(GameConfig *cfg)
{
    return cfg->mode;
}
