// FUN_02084be4 - readable. matched: src/arm9/FUN_02084be4.c
/* Return the GameConfig network link state. */
#include <psz_save.h>

s32 GameConfig_GetLinkState(GameConfig *cfg)
{
    return cfg->link_state;
}
