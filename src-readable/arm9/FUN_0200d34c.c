// FUN_0200d34c - readable. matched: src/arm9/FUN_0200d34c.c
/* Invoke the on_exit callback for a valid Slot-0 game state (0..18). */
#include <psz_core.h>

typedef struct GameStateExitEntry {
    GameStateCallback on_exit;
    u32 _rest[4];
} GameStateExitEntry;

#define g_GameStateExitTable DAT_020ebbc8
extern GameStateExitEntry DAT_020ebbc8[];
extern void FUN_0200d44c(void);

void GameStateManager_ExitState(GameStateManager *mgr, int state_id)
{
    u32 valid = 0;

    do {
        if (state_id <= -1)
            break;
        if (state_id >= GAME_STATE_COUNT)
            break;
        valid = 1;
    } while (0);
    if (valid) {
        g_GameStateExitTable[state_id].on_exit();
        FUN_0200d44c();
    }
}
