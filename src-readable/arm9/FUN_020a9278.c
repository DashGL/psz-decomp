// FUN_020a9278 - readable. matched: src/arm9/FUN_020a9278.c
/* Compute the local player's equipped weapon elemental bonus rate scaled for primary or secondary mode. */
#include <psz_ui_v5.h>

s32 PlayerEquip_CalcElementalRate(s32 rate_mode)
{
    EquipItemBlock equipped_item;
    s32 bonus_rate = 0;

    if (g_LocalPlayerActor) {
        equipped_item = g_LocalPlayerActor->weapon_item;
        bonus_rate = ItemData_GetRarityScore(&equipped_item);
        switch (rate_mode) {
        case 0:
            bonus_rate = (bonus_rate + EQUIP_ELEM_RATE_ROUND) / EQUIP_ELEM_RATE_DIV_A;
            if (bonus_rate <= 0)
                bonus_rate = 1;
            break;
        case 1:
            bonus_rate = (bonus_rate + EQUIP_ELEM_RATE_ROUND) / EQUIP_ELEM_RATE_DIV_B;
            if (bonus_rate <= 0)
                bonus_rate = 1;
            break;
        default:
            bonus_rate = 0;
            break;
        }
    }
    return bonus_rate;
}
