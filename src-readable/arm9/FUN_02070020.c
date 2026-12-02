// FUN_02070020 - readable. matched: src/arm9/FUN_02070020.c
/* Trigger the special player action when idle, setting the active flag and state 20 on success. */
#include <psz_gameplay_v3.h>

void PlayerAction_TriggerSpecial(PlayerActionObj *action)
{
    if (!Gp3_PlayerActionIsBusy(action) &&
        Gp3_PlayerActionStart(action, PLAYER_ACTION_SPECIAL_CMD, action->action_param, 0)) {
        action->action_flags |= PLAYER_ACTION_FLAG_ACTIVE;
        action->action_state = PLAYER_ACTION_SPECIAL_STATE;
    }
}
