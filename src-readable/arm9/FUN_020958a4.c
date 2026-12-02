// FUN_020958a4 - readable. matched: src/arm9/FUN_020958a4.c
/* Return 0 for restricted weapon subtypes 8..13 (excluding 10), and 1 for all other subtypes. */
#include <psz_msg_ui.h>

int UiPlayer_CanEquipWeapon(const UiPlayerActor *actor)
{
    int sub_kind = actor->weapon_slot.sub_kind;
    int in_restricted = 0;
    int can_equip = 1;

    if (sub_kind >= UI_EQUIP_SUB_RESTRICT_MIN && sub_kind <= UI_EQUIP_SUB_RESTRICT_MAX)
        in_restricted = 1;
    if (in_restricted && sub_kind != UI_EQUIP_SUB_RESTRICT_EXEMPT)
        can_equip = 0;
    return can_equip;
}
