// FUN_020a7bd8 - readable. matched: src/arm9/FUN_020a7bd8.c
/* Check whether an item meets the high-tier rarity threshold, carries the special flag bit, or is a special subtype. */
#include <psz_ui_v5.h>

s32 ItemData_IsHighTierOrSpecial(const ItemRecord12 *item)
{
    s32 is_high_tier = 0;
    ItemKey4 item_key = item->key;
    s32 equip_cat = ItemData_GetEquipCategory(item_key.subtype);
    s32 rarity_score = ItemData_GetRarityScore(item);
    ItemRarityLimits limits = g_ItemRarityLimits;

    if (equip_cat >= ITEM_TYPE_MIN && equip_cat < ITEM_TYPE_MAX_EXCL) {
        if (rarity_score >= limits.thresholds[equip_cat - 1])
            is_high_tier = 1;
        else if (equip_cat == ITEM_TYPE_SPECIAL && UI_SIGNED_HIGH_BIT(item->flag_word))
            is_high_tier = 1;
        if (equip_cat == ITEM_TYPE_UNIT_OR_ARMOR && UI_U32_SUB(item->key.subtype, ITEM_SUBTYPE_SPECIAL_BASE) <= ITEM_SUBTYPE_SPECIAL_SPAN)
            is_high_tier = 1;
    } else
        is_high_tier = 1;
    return is_high_tier;
}
