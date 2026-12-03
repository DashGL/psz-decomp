// FUN_020b6c68 - readable. matched: src/arm9/FUN_020b6c68.c
/* Compute an actor's elemental resistance for element slot 1..5 from base, class multiplier, armor, and unit bonuses. */
#include "psz_arm9_final_d.h"

extern "C" int FdStat_CalcElementResist(FdResistOwner *owner, const u8 *armor_key, int elem_slot)
{
    int total = 0;

    if (elem_slot >= 1 && elem_slot <= 5) {
        u8 units_a[80];
        u8 units_b[80];
        FdItemKey key_copy;
        int elem_idx = elem_slot - 1;
        u8 *class_info;

        total += owner->base_resist[elem_idx];
        class_info = owner->get_class_mult();
        if (class_info)
            total = (total * class_info[3]) / 10;
        if (armor_key[0] == 1) {
            FdArmorResistInfo *resist_info;
            key_copy = FD_AS_CITEM_KEY_REF(armor_key);
            resist_info = FdItemDB_GetArmorResist(&key_copy);
            if (resist_info) {
                int bonus;
                switch (elem_slot) {
                case 1:
                    bonus = resist_info->resist_fire;
                    break;
                case 2:
                    bonus = resist_info->resist_ice;
                    break;
                case 3:
                    bonus = resist_info->resist_light;
                    break;
                case 4:
                    bonus = resist_info->resist_dark;
                    break;
                case 5:
                    bonus = resist_info->resist_elec;
                    break;
                default:
                    bonus = 0;
                    break;
                }
                total += bonus;
            }
        }
        FdStat_GetUnitList(owner, units_a);
        total += FdStat_SumUnitBonus(owner, units_a, elem_idx + 21);
        FdStat_GetUnitList(owner, units_b);
        total += FdStat_SumUnitBonus(owner, units_b, 26);
    }
    return total;
}
