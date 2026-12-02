// FUN_020b71b0 - readable. matched: src/arm9/FUN_020b71b0.c
/* Sum weapon-slot contributions for equipment effect 46 across three converted slots. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipStat_SumWeaponEffect46(EquipStatObj *provider)
{
    s32 bonus_sum = 0;
    EquipItemRecord weapon_rec;
    EquipConvertedItem converted;
    EquipItemKey weapon_key;

    provider->GetWeapon(&weapon_rec);
    if (!EquipItem_IsEmpty(&weapon_rec)) {
        weapon_key = weapon_rec.key;
        if (ItemDb_ConvertItem(provider->item_db_handle, &weapon_key, &converted)) {
            for (s32 eff_idx = 0; eff_idx < EQUIP_WEAPON_EFFECT_COUNT; eff_idx++) {
                if (EquipWeapon_GetEffectId(&converted, eff_idx) == EQUIP_EFF_ARMOR_WEAPON_46)
                    bonus_sum += ItemEffect_ScaleValue(
                        EquipWeapon_GetEffectId(&converted, eff_idx),
                        converted.slot_values[eff_idx]);
            }
        }
    }
    return bonus_sum;
}

#ifdef __cplusplus
}
#endif
