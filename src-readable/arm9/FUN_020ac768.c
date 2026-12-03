// FUN_020ac768 - readable. matched: src/arm9/FUN_020ac768.c
/* Assign the actor's primary action slot from item_id, record it in the action manager, and broadcast. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void ActionActor_SetPrimaryItem(G8ActionActor *actor, int item_id)
{
    if (!G8ActionActor_IsLocked(actor)) {
        G8EquipSlot_Assign(&actor->active_slot,
                           G8ActionMgr_LookupEntry(G8ActionMgr_Get()->entry_table, item_id));
        G8ActionMgr_RecordPrimary(G8ActionMgr_Get(), item_id);
        actor->on_action_applied();
        G8Action_NotifySlot(actor->actor_id, &actor->active_slot, 1);
    }
}

#ifdef __cplusplus
}
#endif
