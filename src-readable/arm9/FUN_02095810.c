// FUN_02095810 - readable. matched: src/arm9/FUN_02095810.c
/* Copy unit slot unit_idx (< 4) into out_unit when kind == UNIT (2) and return 1, else 0. */
#include <psz_msg_ui.h>

int UiPlayer_GetUnitSlot(UiPlayerActor *actor, UiEquipSlot *out_unit, u32 unit_idx)
{
    if (unit_idx < UI_ACTOR_UNIT_SLOT_COUNT) {
        UiEquipSlot *unit_slot = &actor->unit_slots[unit_idx];

        if (unit_slot->kind == UI_EQUIP_KIND_UNIT) {
            PlayerEquipItem_Copy(out_unit, unit_slot);
            return 1;
        }
    }
    return 0;
}
