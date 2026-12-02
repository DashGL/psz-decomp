// FUN_0200d378 - readable. matched: src/arm9/FUN_0200d378.c
/* Invoke the per-frame on_update callback for a valid Slot-0 game state (0..18). */
#include <psz_core.h>

typedef struct GameStateUpdateEntry {
    GameStateCallback on_update;
    u32 _rest[4];
} GameStateUpdateEntry;

#define g_GameStateUpdateTable D_020ebbc4
extern GameStateUpdateEntry D_020ebbc4[];
extern void FUN_0200d454(void);

void GameStateManager_TickState(GameStateManager *mgr, int state_id)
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
        FUN_0200d454();
        g_GameStateUpdateTable[state_id].on_update();
    }
}
