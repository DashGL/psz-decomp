// FUN_0208b6b0 - readable. matched: src/arm9/FUN_0208b6b0.c
/* Test whether a weapon or armor item meets its rare grind threshold and has its special flag bit set. */
#include <psz_ui_v6.h>

s32 ItemSlot_IsRareEquippedMax(void *owner, ItemSlotEntry *item)
{
    s32 min_grind = -1;
    ItemCodeKey key_c;
    ItemCodeKey key_b;
    ItemCodeKey key_a;

    if (UiV6_ItemMatchesCategory(item, ITEM_KIND_WEAPON) &&
        (key_a = item->key, !UiV6_ItemMatchesSubKind(&key_a, ITEM_SUBKIND_SPECIAL_WEAPON))) {
        ItemWeaponParam *wpn_param;
        key_c = item->key;
        wpn_param = UiV6_GetWeaponParam(&key_c);
        if (wpn_param)
            min_grind = wpn_param->rare_grind_min;
    } else if (UiV6_ItemMatchesCategory(item, ITEM_KIND_ARMOR)) {
        ItemArmorParam *arm_param;
        key_b = item->key;
        arm_param = UiV6_GetArmorParam(&key_b);
        if (arm_param)
            min_grind = arm_param->rare_grind_min;
    }
    if (min_grind == -1)
        return 0;
    if (min_grind <= UIV6_EXTRACT_U7_AT25(item->packed_grind) &&
        UIV6_EXTRACT_BIT12(item->equip_flags) == 1)
        return 1;
    return 0;
}
