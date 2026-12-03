// FUN_0208fb84 - readable. matched: src/arm9/FUN_0208fb84.c
/* Validate and broadcast combat action type 10 for the given actor, applying it locally if not remote-controlled. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

int CombatActor_DispatchAction10(G8CombatActor *actor, int param_a, int param_b, int param_c)
{
    int session_desc[5];
    if (actor) {
        G8Session_InitDesc(session_desc, g_G8ActiveSessionPtr);
        if (!G8Session_IsBlocked(session_desc, 0) &&
            G8Combat_CanExecuteAction(actor->actor_id, G8_COMBAT_ACT_TYPE_10)) {
            if (!actor->is_remote_controlled())
                G8CombatActor_ApplyAction(actor, param_a);
            G8CombatNet_SendAction(g_G8CombatNetMgr, actor->actor_id, actor->action_yaw,
                                   G8_COMBAT_ACT_TYPE_10, param_a, param_b, param_c);
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
