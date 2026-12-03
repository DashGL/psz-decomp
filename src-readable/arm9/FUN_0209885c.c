// FUN_0209885c - readable. matched: src/arm9/FUN_0209885c.c
/* Validate and invoke an AI action callback from the global category/sub-index dispatch table on the runner's actor. */
#define G8_USE_AI_GET_ACTOR_2ARG
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void AiRunner_DispatchAction(G8AiActionRunner *runner, void *cmd_ptr, int target_slot, int flags)
{
    s8 *cmd = G8_AS_S8_PTR(cmd_ptr);
    if (cmd[0] >= 0 && cmd[0] < 7) {
        G8AiActionActor *actor = G8_AS_AI_ACTION_ACTOR(G8AiHandle_GetActor(runner, cmd[0]));
        if (actor && g_G8AiActionTables[cmd[0]] && !G8ActionActor_IsLocked(actor) &&
            actor->can_accept_action() && cmd[1] < g_G8AiActionCounts[cmd[0]]) {
            G8AiActionCallback action_cb;
            G8AiActor_PrepareCmd(actor, cmd);
            actor->action_flags &= ~G8_COMBO_FLAG_WINDOW_CLEAR;
            if (G8_IN_RANGE_U8_S8(cmd[0], 1, 1) && G8_IN_RANGE_U8_S8(cmd[1], 2, 1))
                actor->action_flags |= 0x400000u;
            action_cb = g_G8AiActionTables[cmd[0]][cmd[1]];
            if (action_cb) {
                action_cb(actor, 0, target_slot, flags);
                runner->state = 2;
            }
            if (G8_IN_RANGE_U8_S8(cmd[0], 1, 1) && G8_IN_RANGE_U8_S8(cmd[1], 2, 1))
                actor->action_flags &= ~0x400000u;
        }
    }
}

#ifdef __cplusplus
}
#endif
