// FUN_0204ea84 - readable. matched: src/arm9/FUN_0204ea84.c
/* Consume the requested stack amount of a matching item from the player's equip bag. */
#include <psz_stage_v3.h>

s32 UiConsumable_TryConsume(void *item_desc, s32 consume_count)
{
    s32 consumed = 0;
    s32 slot_id = Inventory_FindLastMatchingV3(item_desc);
    void *inv = &EquipBag_GetInstanceV3()->inventory;
    if (slot_id != STAGE_V3_HANDLE_NONE) {
        s32 cur_count = SaveItem_GetStackCountV3(Inventory_GetSlotV3(inv, slot_id));
        if (cur_count > consume_count) {
            Inventory_SetSlotCountV3(inv, slot_id, consume_count);
            consumed = 1;
        } else if (cur_count == consume_count) {
            Inventory_SetSlotCountV3(inv, slot_id, STAGE_V3_HANDLE_NONE);
            consumed = 1;
        }
    }
    return consumed;
}
