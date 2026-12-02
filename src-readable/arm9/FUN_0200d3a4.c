// FUN_0200d3a4 - readable. matched: src/arm9/FUN_0200d3a4.c
/* Queue a Slot-0 game state transition (0..18) if none is pending, configuring
 * fade-out/fade-in flags (skipping auto fade-in for title, field, and ending). */
#include <psz_core.h>

enum GameStateNoAutoFadeIn {
    GS_TITLE  = 0,
    GS_FIELD  = 1,
    GS_ENDING = 12
};

int GameStateManager_RequestTransition(GameStateManager *mgr, int state_id, int use_fade)
{
    u32 valid = 0;

    do {
        if (state_id <= -1)
            break;
        if (state_id >= GAME_STATE_COUNT)
            break;
        valid = 1;
    } while (0);
    if (!valid)
        return 0;
    if (mgr->next_state != -1)
        return 0;
    mgr->next_state = state_id;
    mgr->transition_flags = 0;
    if (use_fade) {
        mgr->transition_flags |= 2;
        if (state_id != GS_FIELD && state_id != GS_TITLE && state_id != GS_ENDING)
            mgr->transition_flags |= 1;
    }
    return 1;
}
