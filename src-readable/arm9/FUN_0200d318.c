// FUN_0200d318 - readable. matched: src/arm9/FUN_0200d318.c
/* Invoke the on_enter callback for a valid Slot-0 game state (0..18). */
#include <psz_core.h>

typedef struct GameStateEnterEntry {
    GameStateCallback on_enter;
    u32 _rest[4];
} GameStateEnterEntry;

#define g_GameStateEnterTable DAT_020ebbc0
extern GameStateEnterEntry DAT_020ebbc0[];
extern void FUN_0200d448(void);
extern void FUN_02051ca8(int);

enum StateValidity {
    STATE_INVALID = 0,
    STATE_VALID   = 1
};

void GameStateManager_EnterState(GameStateManager *mgr, int state_id)
{
    enum StateValidity valid = STATE_INVALID;

    if (state_id > -1 && state_id < GAME_STATE_COUNT)
        valid = STATE_VALID;
    if (valid != STATE_INVALID) {
        FUN_0200d448();
        FUN_02051ca8(state_id);
        g_GameStateEnterTable[state_id].on_enter();
    }
}
