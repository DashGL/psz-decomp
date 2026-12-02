// FUN_02084534 - readable. matched: src/arm9/FUN_02084534.c
/* Resolve a weapon (category 0..16, tier 0..3, sub_id) to its flat index in wpnprm.rel. */
#include <psz_item.h>

int WeaponParamTable_FindIndex(const WeaponParamTable *table, const ItemDesc *desc)
{
    int type = desc->category;
    int tier = desc->tier;

    if (type < WEAPON_TYPE_COUNT && tier < ITEM_RARITY_TIER_COUNT) {
        int bucket = tier + (type << 2);
        int flat_index = table->offsets[bucket];

        flat_index += desc->sub_id;
        if (flat_index < table->offsets[bucket + 1])
            return flat_index;
    }
    return -1;
}
