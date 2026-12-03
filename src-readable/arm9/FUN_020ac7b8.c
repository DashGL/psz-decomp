// FUN_020ac7b8 - readable. matched: src/arm9/FUN_020ac7b8.c
/* Notify the action slot, commit the action manager, and invoke the virtual post-action callback if unlocked. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void ActionActor_ApplyActiveAndNotify(G8ActionActor *actor)
{
    if (!G8ActionActor_IsLocked(actor)) {
        G8Action_NotifySlot(actor->actor_id, &actor->active_slot, 1);
        G8ActionMgr_Commit(G8ActionMgr_Get());
        actor->on_action_applied();
    }
}

#ifdef __cplusplus
}
#endif
