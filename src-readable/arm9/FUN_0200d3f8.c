// FUN_0200d3f8 - readable. matched: src/arm9/FUN_0200d3f8.c
/* Return whether the current game state uses alternate GX SwapBuffers mode (bitmask over states 0..17). */
#define FA_SELF_0200D3F8
#include "psz_arm9_final_a.h"

#ifdef __cplusplus
extern "C" {
#endif

int FaGameState_UsesAltSwapMode(FaGameStateView *state_view)
{
    return (state_view->curr_state <= FA_SWAP_BUF_STATE_MAX
            && ((1u << state_view->curr_state) & FA_SWAP_BUF_STATE_MASK));
}

#ifdef __cplusplus
}
#endif
