// FUN_0200d418 - readable. matched: src/arm9/FUN_0200d418.c
/* Return 1 when the current game state is state 7 or 13, which bypasses the main-loop VBlank wait. */
#define FA_SELF_0200D418
#include "psz_arm9_final_a.h"

int FaGameState_SkipsFrameWait(GameStateManager *mgr)
{
    int skip_wait = 1;
    if (mgr->curr_state != 7 && mgr->curr_state != 13)
        skip_wait = 0;
    return skip_wait;
}
