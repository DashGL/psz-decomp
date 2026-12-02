// FUN_020a4ba8 - readable. matched: src/arm9/FUN_020a4ba8.c
/* Destroy the global menu owner when the next game state is inactive, then free the dialog buffer. */
#include <psz_ui_v3.h>

void MenuMgr_ReleaseInactiveOwner(void)
{
    GameStateManager *state_a = GameStateManager_GetInstance();
    GameStateManager *state_b = GameStateManager_GetInstance();

    if (!GameState_IsStateActive(state_b, state_a->next_state)) {
        UiV3_VirtualObj *active_owner = g_MenuMgrState.owner;

        if (active_owner) {
            UIV3_DELETE_VIRTUAL(active_owner);
            g_MenuMgrState.owner = 0;
        }
    }
    HudDialogMgr_FreeBuffer();
}
