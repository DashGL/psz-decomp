// FUN_020ac8b8 - readable. matched: src/arm9/FUN_020ac8b8.c
/* Equip an item into the actor's indexed slot (0..79), record the change in the action manager, and notify. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void ActionActor_EquipSlotItem(G8ActionActor *actor, int item_id, u32 slot_idx)
{
    if (!G8ActionActor_IsLocked(actor) && slot_idx < G8_EQUIP_SLOT_LIMIT) {
        void *entry_ptr = G8ActionMgr_LookupEntry(G8ActionMgr_Get()->entry_table, item_id);
        G8EquipSlot_Assign(&actor->equip_slots[slot_idx], entry_ptr);
        G8ActionMgr_RecordEquip(G8ActionMgr_Get(), item_id, slot_idx);
        actor->on_action_applied();
    }
}

#ifdef __cplusplus
}
#endif
