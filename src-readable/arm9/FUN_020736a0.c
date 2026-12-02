// FUN_020736a0 - readable. matched: src/arm9/FUN_020736a0.c
/* Return 1 when the active top-level game state is an online lobby or field state (4 or 5). */
#include <psz_action_ui.h>

int NetSession_IsOnlineGameState(void)
{
    switch (GameStateManager_GetInstance()->curr_state) {
    case NET_GAME_STATE_ONLINE_A:
    case NET_GAME_STATE_ONLINE_B:
        return 1;
    default:
        return 0;
    }
}
