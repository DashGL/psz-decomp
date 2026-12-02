// FUN_02084be0 - readable. matched: src/arm9/FUN_02084be0.c
/* Set the GameConfig network link state. */
#include <psz_save.h>

void GameConfig_SetLinkState(GameConfig *cfg, s32 link_state)
{
    cfg->link_state = link_state;
}
