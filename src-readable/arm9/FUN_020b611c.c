// FUN_020b611c - readable. matched: src/arm9/FUN_020b611c.c
/* Sum matching ATP effect bonuses across the equipped armor's two effect slots. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_SumArmorEffectAtp(EquipStatObj *provider)
{
    EquipItemRecord armor_rec;
    s32 total_bonus = 0;

    if (provider->GetArmor(&armor_rec) == 1) {
        EquipItemKey armor_key = armor_rec.key;
        EquipArmorTableRow *armor_row = ItemDb_FindArmorRow(&armor_key);

        if (armor_row) {
            for (s32 eff_idx = 0; eff_idx < EQUIP_ARMOR_EFFECT_COUNT; eff_idx++) {
                if (EquipArmor_GetEffectId(armor_row, eff_idx) == EQUIP_EFF_ATP)
                    total_bonus += EquipArmor_EvalEffectSlot(armor_row, eff_idx);
            }
        }
    }
    return total_bonus;
}

#ifdef __cplusplus
}
#endif
