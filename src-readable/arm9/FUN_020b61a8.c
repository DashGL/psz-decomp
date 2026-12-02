// FUN_020b61a8 - readable. matched: src/arm9/FUN_020b61a8.c
/* Copy the equipped unit item at slot_idx into out_slot if the slot is valid and non-empty. */
#include <psz_engine_v2.h>

s32 EquipSlots_CopyUnitItem(void *ctx, EquipItemSlot *out_slot, u32 slot_idx)
{
    if (slot_idx < EQUIP_UNIT_SLOT_COUNT) {
        EquipItemSlot fetched = *EquipBag_GetUnitItem(EquipBag_GetInstance(), slot_idx);
        if (!EquipItem_IsEmpty(&fetched)) {
            out_slot->head = fetched.head;
            out_slot->tail = fetched.tail;
            return 1;
        }
    }
    return 0;
}
