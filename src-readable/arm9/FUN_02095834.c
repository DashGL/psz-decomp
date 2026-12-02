// FUN_02095834 - readable. matched: src/arm9/FUN_02095834.c
/* Copy the equipped weapon slot into out_weapon when kind == WEAPON (0) and return 1, else 0. */
#include <psz_msg_ui.h>

int UiPlayer_GetWeaponSlot(UiPlayerActor *actor, UiEquipSlot *out_weapon)
{
    if (actor->weapon_slot.kind == UI_EQUIP_KIND_WEAPON) {
        PlayerEquipItem_Copy(out_weapon, &actor->weapon_slot);
        return 1;
    }
    return 0;
}
