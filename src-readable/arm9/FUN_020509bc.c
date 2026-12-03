// FUN_020509bc - readable. matched: src/arm9/FUN_020509bc.c
/* Select the drop-box model ID for an item based on its category, special flag, and 6-star rarity threshold. */
#include "psz_game_v9.h"

u32 DropBox_SelectModelByItem(G9DropBoxModelTable *table, const G9ItemKey4 *item_key)
{
    if (item_key->bytes[0] == G9_ITEM_CAT_WEAPON) {
        if (item_key->bytes[1] == G9_WEAPON_SUB_RARE_SPEC)
            return table->rare_box_model;
        {
            G9ItemKey4 key_copy = *item_key;
            G9WeaponSpecHdr *spec = G9_AS_WEAPON_SPEC(G9ItemDB_GetWeaponSpec(&key_copy));
            if (item_key->bytes[3] == G9_ITEM_FLAG_SPECIAL_RARE
                || (spec && ((spec->rarity_bits >> 11) + 1) >= G9_ITEM_RARE_STAR_MIN))
                return table->rare_box_model;
            return table->weapon_model;
        }
    }
    if (item_key->bytes[0] == G9_ITEM_CAT_ARMOR) {
        G9ItemKey4 key_copy = *item_key;
        G9ItemSpec16 *spec = G9_AS_ITEM_SPEC16(G9ItemDB_GetArmorSpec(&key_copy));
        if (item_key->bytes[3] == G9_ITEM_FLAG_SPECIAL_RARE || (spec && (spec->rarity + 1) >= G9_ITEM_RARE_STAR_MIN))
            return table->rare_box_model;
        return table->armor_unit_model;
    }
    if (item_key->bytes[0] == G9_ITEM_CAT_MESETA)
        return table->meseta_model;
    if (item_key->bytes[0] == G9_ITEM_CAT_UNIT) {
        G9ItemKey4 key_copy = *item_key;
        G9ItemSpec8 *spec = G9_AS_ITEM_SPEC8(G9ItemDB_GetUnitSpec(&key_copy));
        if (item_key->bytes[3] == G9_ITEM_FLAG_SPECIAL_RARE || (spec && (spec->rarity + 1) >= G9_ITEM_RARE_STAR_MIN))
            return table->rare_box_model;
        return table->armor_unit_model;
    }
    if (item_key->bytes[0] == G9_ITEM_CAT_CONSUMABLE) {
        G9ItemKey4 key_copy = *item_key;
        G9ItemSpec16 *spec = G9_AS_ITEM_SPEC16(G9ItemDB_GetConsumableSpec(&key_copy));
        if (item_key->bytes[3] == G9_ITEM_FLAG_SPECIAL_RARE || (spec && (spec->rarity + 1) >= G9_ITEM_RARE_STAR_MIN))
            return table->rare_box_model;
        return table->consumable_model;
    }
    return table->consumable_model;
}
