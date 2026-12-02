// FUN_020959d0 - readable. matched: src/arm9/FUN_020959d0.c
/* Overwrite the player's equipped armor slot from src_armor via PlayerEquipItem_Copy. */
#include <psz_msg_ui.h>

UiEquipSlot *UiPlayer_SetArmorSlot(UiPlayerActor *actor, const UiEquipSlot *src_armor)
{
    return PlayerEquipItem_Copy(&actor->armor_slot, src_armor);
}
