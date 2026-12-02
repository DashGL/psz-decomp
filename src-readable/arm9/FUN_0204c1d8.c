// FUN_0204c1d8 - readable. matched: src/arm9/FUN_0204c1d8.c
/* Resolve the weapon model selector for non-saber, non-Mag weapons and return 0 if lookup fails. */
#include <psz_stage_v4.h>

s32 WeaponActor_QueryModelSelector(AuraFxBaseV4 *node, s32 *out_sel)
{
    s32 found_selector = 1;
    BattleItemKey4V4 key_d, key_a, key_b, key_c;
    *out_sel = STAGE_V4_HANDLE_NONE;
    key_a = node->item_key_d0;
    if (CombatItem_IsCategory(key_a.bytes, PLAYER_ITEM_CAT_WEAPON)) {
        key_b = node->item_key_d0;
        if (!CombatItem_IsSubCategory(key_b.bytes, PLAYER_ITEM_SUB_SABER)) {
            key_c = node->item_key_d0;
            if (!CombatItem_IsSubCategory(key_c.bytes, PLAYER_ITEM_SUB_MAG)) {
                key_d = node->item_key_d0;
                *out_sel = Weapon_ExtractModelSelector(node->owner_slot, &key_d);
                if (*out_sel < 0)
                    found_selector = 0;
            }
        }
    }
    return found_selector;
}
