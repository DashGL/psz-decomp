// FUN_0200d16c - readable. matched: src/arm9/FUN_0200d16c.c
/* Return the singleton GameStateManager pointer. */
#include <psz_core.h>

#define g_GameStateManager D_02101df8
extern GameStateManager *D_02101df8;

GameStateManager *GameStateManager_GetInstance(void)
{
    return g_GameStateManager;
}
