// FUN_020906f4 - readable. matched: src/arm9/FUN_020906f4.c
/* Consume a Sol Atomizer outside city areas and broadcast slot-3 consumable network sync. */
#include <psz_msg_ui.h>

int UiConsumable_UseSlot3(UiPlayerActor *actor)
{
    UiItemPayload item_copy;
    UiAreaKeyBuf area_key;
    UiItemPayload item_spec;

    if (actor) {
        AreaManager_CopyCurrentKey(&area_key, g_AreaManager);
        if (!AreaKey_GetCityVariant(&area_key, 0)) {
            UiConsumable_InitItem(&item_spec, CONSUMABLE_ITEM_SOL_ATOMIZER, 1);
            item_copy = item_spec;
            if (UiConsumable_TryConsume(&item_copy, 1)) {
                NetSync_SendConsumableUse(g_NetConsumableSyncBuf, actor->player_id, CONSUMABLE_SYNC_SLOT_3);
                return 1;
            }
        }
    }
    return 0;
}
