// FUN_02046694 - readable. matched: src/arm9/FUN_02046694.c
/* Look up the weapon combo effect ID from g_WeaponComboEffectTable for a melee/ranged weapon item key. */
#include <psz_combat.h>

s32 CombatWeapon_LookupComboEffect(void *ctx, BattleItemKey *item_key)
{
    s32 tier_idx;
    u32 sub_cat = item_key->sub_category;
    s32 effect_id = COMBAT_INVALID_INDEX;
    BattleItemKey copy_tier, copy_cat, copy_sub;

    copy_cat = *item_key;
    if (CombatItem_HasCategory(&copy_cat, COMBAT_WEAPON_CAT_MELEE) && sub_cat != COMBAT_WEAPON_SUBCAT_MAG) {
        tier_idx = 0;
        copy_sub = *item_key;
        if (!CombatItem_HasSubCategory(&copy_sub, COMBAT_WEAPON_CAT_MELEE)) {
            copy_tier = *item_key;
            tier_idx = CombatItem_GetComboTier(&copy_tier);
        }
        if (tier_idx >= 0 && tier_idx < COMBAT_COMBO_TIER_COUNT) {
            effect_id = g_WeaponComboEffectTable[sub_cat][tier_idx];
            if (sub_cat == COMBAT_WEAPON_SUBCAT_GUNBLADE && tier_idx == COMBAT_COMBO_FALLBACK_TIER)
                effect_id = g_WeaponComboEffectTable[sub_cat][0];
        }
    }
    return effect_id;
}
