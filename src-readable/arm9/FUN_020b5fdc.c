// FUN_020b5fdc - readable. matched: src/arm9/FUN_020b5fdc.c
/* Combine base character EVP with four equipment-derived EVP modifiers. */
#include <psz_engine_v5.h>

s32 EquipStat_ComputeTotalEvp(CharEquipCtx *ctx, void *weapon_item, void *unused_mag,
                              void *armor_item, void *unit_slots)
{
    s32 base_evp = ctx->stats.base_evp + ctx->stats.bonus_evp;
    s32 armor_bonus = EquipStat_GetEvpArmorBonus(ctx, armor_item);
    s32 combo_bonus = EquipStat_GetEvpComboBonus(ctx, weapon_item, armor_item);
    s32 unit_bonus = EquipStat_GetEvpUnitBonus(ctx, unit_slots);
    s32 weapon_bonus = EquipStat_GetEvpWeaponBonus(ctx, weapon_item);

    return armor_bonus + (combo_bonus + (unit_bonus + (weapon_bonus + base_evp)));
}
