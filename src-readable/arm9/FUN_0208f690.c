// FUN_0208f690 - readable. matched: src/arm9/FUN_0208f690.c
/* Reset a combat actor's heading to its input yaw, notify its turn hook in mode 2, and broadcast the turn packet. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

int CombatActor_SyncHeadingTurn(G8CombatActor *actor)
{
    int session_desc[5];
    if (actor) {
        actor->set_action_state(G8_COMBAT_TURN_STATE, 0, 0);
        G8Session_InitDesc(session_desc, g_G8ActiveSessionPtr);
        if (!G8Session_IsBlocked(session_desc, 0)) {
            if (actor->action_mode != G8_COMBAT_MODE_SYNC_TARGET)
                actor->action_yaw = actor->input_yaw;
            else {
                actor->target_yaw = actor->input_yaw;
                actor->action_yaw = actor->input_yaw;
                actor->on_turn_sync();
            }
            G8CombatNet_SendTurn(g_G8CombatNetMgr, actor->actor_id, actor->input_yaw);
            G8CombatActor_ApplyTurn(actor, actor->input_yaw);
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
