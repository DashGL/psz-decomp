// FUN_0200d124 - readable. matched: src/arm9/FUN_0200d124.c
/* Allocate and construct the singleton GameStateManager if not yet created. */
#include <psz_core.h>

#define g_GameStateManager D_02101df8
extern GameStateManager *D_02101df8;

void GameStateManager_Create(void)
{
    if (!g_GameStateManager) {
        GameStateManager *mgr = psz_new(sizeof(GameStateManager));
        if (mgr)
            mgr = GameStateManager_Ctor(mgr);
        g_GameStateManager = mgr;
    }
}
