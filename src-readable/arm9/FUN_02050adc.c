// FUN_02050adc - readable. matched: src/arm9/FUN_02050adc.c
/* Look up an item's star rarity (1..7) across weapon, armor, unit, and mag/tool tables. */
#include <psz_gameplay_v5.h>

s32 ItemParam_GetStarRarity(void *unused_ctx, ItemKey4 *item_key)
{
    s32 rarity = 0;

    if (item_key->bytes[0] == ITEM_CAT_WEAPON) {
        ItemKey4 copy_w = *item_key;
        ItemWeaponParam *wpn = ItemParam_FindWeapon(&copy_w);
        if (wpn)
            rarity = (wpn->rarity_bits >> 11) + 1;
    } else if (item_key->bytes[0] == ITEM_CAT_ARMOR) {
        ItemKey4 copy_a = *item_key;
        ItemU16Bitfield *arm = ItemParam_FindArmor(&copy_a);
        if (arm)
            rarity = arm->low5 + 1;
    } else if (item_key->bytes[0] == ITEM_CAT_UNIT) {
        ItemKey4 copy_u = *item_key;
        ItemU8Bitfield *unit = ItemParam_FindUnit(&copy_u);
        if (unit)
            rarity = unit->low5 + 1;
    } else if (item_key->bytes[0] == ITEM_CAT_MAG_OR_TOOL) {
        ItemKey4 copy_m = *item_key;
        u16 *mag = ItemParam_FindMagOrTool(&copy_m);
        if (mag)
            rarity = GP5_AS_U16_BF(mag)->low5 + 1;
    }
    if (rarity > ITEM_STAR_RARITY_MAX)
        rarity = ITEM_STAR_RARITY_MAX;
    return rarity;
}
