// FUN_0200d148 - readable. matched: src/arm9/FUN_0200d148.c
/* Destroy and free the singleton GameStateManager if present. */
#include <psz_core.h>

#define g_GameStateManager D_02101df8
extern GameStateManager *D_02101df8;

void GameStateManager_Destroy(void)
{
    GameStateManager *mgr = g_GameStateManager;

    if (mgr) {
        if (mgr) {
            GameStateManager_Dtor(mgr);
            psz_delete(mgr);
        }
        g_GameStateManager = 0;
    }
}
