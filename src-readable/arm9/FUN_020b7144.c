// FUN_020b7144 - readable. matched: src/arm9/FUN_020b7144.c
/* Sum armor and five unit-slot contributions for equipment effect 46. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_SumArmorAndUnitEffect46(EquipStatObj *provider)
{
    s32 bonus_sum = 0;
    EquipItemRecord unit_slots[EQUIP_UNIT_SLOT_COUNT];
    EquipItemRecord armor_rec;
    EquipItemKey armor_key;

    provider->GetArmor(&armor_rec);
    if (!EquipItem_IsEmpty(&armor_rec)) {
        EquipArmorTableRow *armor_row;

        armor_key = armor_rec.key;
        armor_row = ItemDb_FindArmorRow(&armor_key);
        if (armor_row) {
            for (s32 eff_idx = 0; eff_idx < EQUIP_ARMOR_EFFECT_COUNT; eff_idx++) {
                if (EquipArmor_GetEffectId(armor_row, eff_idx) == EQUIP_EFF_ARMOR_WEAPON_46)
                    bonus_sum += EquipArmor_EvalEffectSlot(armor_row, eff_idx);
            }
        }
    }
    EquipUnit_CollectAllSlots(provider, unit_slots);
    return bonus_sum + EquipUnit_AggregateEffect(provider, unit_slots, EQUIP_EFF_ARMOR_WEAPON_46);
}

#ifdef __cplusplus
}
#endif
