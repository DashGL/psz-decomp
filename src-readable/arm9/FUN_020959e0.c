// FUN_020959e0 - readable. matched: src/arm9/FUN_020959e0.c
/* Overwrite equipped unit slot unit_idx (< 4) from src_unit via PlayerEquipItem_Copy. */
#include <psz_msg_ui.h>

void UiPlayer_SetUnitSlot(UiPlayerActor *actor, const UiEquipSlot *src_unit, u32 unit_idx)
{
    if (unit_idx < UI_ACTOR_UNIT_SLOT_COUNT)
        PlayerEquipItem_Copy(&actor->unit_slots[unit_idx], src_unit);
}
