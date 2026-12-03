// FUN_020b40a4 - readable. matched: src/arm9/FUN_020b40a4.c
/* Collect a dropped field item or meseta by drop_id into the player's inventory, or play the full-bag effect. */
#include "psz_game_v8.h"

void LockOnState_CollectPickup(G8LockOnState *lock_state, int drop_id)
{
    int is_found = 0;
    int idx = 0;
    int collected, meseta_gain;
    G8PickupDropObj *drop_obj;
    G8PlayerProfile *profile;
    for (; idx < g_G8PickupTableHeader.count; idx++) {
        if (drop_id == g_G8PickupTableEntries[idx].id) {
            is_found = 1;
            break;
        }
    }
    if (!is_found)
        return;
    drop_obj = G8Pickup_GetDropObj(lock_state);
    if (!drop_obj)
        return;
    {
        G8PickupItem16 drop_item = drop_obj->item;
        G8PickupHead4 item_head;
        VecFx32 fail_pos;
        collected = 0;
        item_head = G8_PICKUP_HEAD4(drop_item);
        if (G8Item_CheckCategory(&item_head, 4)) {
            profile = G8ActionMgr_GetLocalSlot(G8ActionMgr_Get());
            if (G8_AS_S32(profile->meseta) < G8_MAX_MESETA) {
                meseta_gain = G8Item_GetMesetaValue(&drop_item);
                profile->meseta += meseta_gain;
                if (G8_AS_S32(profile->meseta) > G8_MAX_MESETA)
                    profile->meseta = G8_MAX_MESETA;
                collected = 1;
            }
        } else if (G8Inventory_AddItem(G8ActionMgr_Get()->entry_table, &drop_item, 0) != -1)
            collected = 1;
        if (collected) {
            lock_state->target_id = G8_LOCKON_ID_NONE;
            lock_state->best_priority = -1;
            G8PickupMgr_RemoveDrop(G8PickupMgr_Get(), drop_id);
        } else {
            fail_pos.x = 0;
            fail_pos.y = 0;
            fail_pos.z = 0;
            if (drop_obj->visual)
                fail_pos = drop_obj->visual->pos;
            G8StageFx_PlayAtPos(0, 5, &fail_pos, -1);
        }
    }
}
