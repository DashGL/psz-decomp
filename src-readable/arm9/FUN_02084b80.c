// FUN_02084b80 - readable. matched: src/arm9/FUN_02084b80.c
/* Construct a GameConfig object with its vtable and unset mode/link fields. */
#include <psz_save.h>

extern u32 g_GameConfigVtable[];

GameConfig *GameConfig_Ctor(GameConfig *cfg)
{
    cfg->vtable = g_GameConfigVtable;
    cfg->mode = GAME_CONFIG_UNSET;
    cfg->sub_mode = GAME_CONFIG_UNSET;
    cfg->link_state = GAME_CONFIG_UNSET;
    return cfg;
}
