// FUN_02070768 - readable. matched: src/arm9/FUN_02070768.c
/* Enqueue an actor action arg immediately in states 23/25, or trigger vtable slot 41 and defer. */
#include <psz_game_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void ActorAction_QueueOrTransition(G6PlayerActor *actor, void *action_arg)
{
    s32 cur_state = actor->action_state;

    if (cur_state == 0x19 || cur_state == 0x17)
        ActionQueue_PushArg(actor->action_queue_b, action_arg);
    else {
        G6_AS_ACTION_VOBJ(actor)->onActionTransition(actor->yaw, 2);
        ActionQueue_PushArg(actor->action_queue_a, action_arg);
        TaskQueue_DeferCallback(1, ActorAction_DeferredExec, actor, 0);
    }
}

#ifdef __cplusplus
}
#endif
