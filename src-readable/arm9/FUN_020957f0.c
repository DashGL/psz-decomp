// FUN_020957f0 - readable. matched: src/arm9/FUN_020957f0.c
/* Copy the equipped armor slot into out_armor when kind == ARMOR (1) and return 1, else 0. */
#include <psz_msg_ui.h>

int UiPlayer_GetArmorSlot(UiPlayerActor *actor, UiEquipSlot *out_armor)
{
    if (actor->armor_slot.kind == UI_EQUIP_KIND_ARMOR) {
        PlayerEquipItem_Copy(out_armor, &actor->armor_slot);
        return 1;
    }
    return 0;
}
