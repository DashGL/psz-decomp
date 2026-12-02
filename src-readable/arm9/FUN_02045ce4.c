// FUN_02045ce4 - readable. matched: src/arm9/FUN_02045ce4.c
// Resolves an item's (category, tier, sub_id) and resource slot/hand to a 10-bit item/weapon.zarc entry index.

#include <psz_effect.h>

#define WEAPON_ZARC_INDEX_NONE 0x3ff

extern WeaponZarcEntry g_MagZarcTable[1][5];
extern WeaponZarcEntry g_WeaponZarcTable[1][27];

int WeaponZarc_ResolveEntryIndex(const ItemIdKey *key, int res_slot, int hand, int selector) {
    int result = -1;
    WeaponZarcEntry *entry = 0;

    if (Item_IsCategory(key, 0)) {
        int tier;
        int cat;
        int valid;

        cat = key->bytes[1];
        valid = 0;
        tier = key->bytes[3];
        if (cat >= 0 && cat < 18)
            valid = 1;
        if (valid && !Item_IsSubCategory(key, 0)) {
            if (Item_IsSubCategory(key, 17))
                entry = &g_MagZarcTable[tier][key->bytes[2]];
            else if (selector >= 0) {
                int flat_idx = WeaponIdDB_GetTierFlatIndex(cat, tier, selector);
                entry = &g_WeaponZarcTable[cat - 1][flat_idx];
            }
        }
    }
    if (entry) {
        if (entry->mdl_main | entry->mdl_sub | entry->tex | entry->anim_a | entry->anim_b | entry->bullet) {
            if (res_slot == 0) {
                if (hand != 1 && entry->mdl_main != WEAPON_ZARC_INDEX_NONE)
                    result = entry->mdl_main;
                else if (hand == 1 && entry->mdl_sub != WEAPON_ZARC_INDEX_NONE)
                    result = entry->mdl_sub;
            } else if (res_slot == 1 && entry->tex != WEAPON_ZARC_INDEX_NONE) {
                if ((hand != 1 && entry->mdl_main != WEAPON_ZARC_INDEX_NONE) || (hand == 1 && entry->mdl_sub != WEAPON_ZARC_INDEX_NONE))
                    result = entry->tex;
            } else if (res_slot == 2 && entry->anim_a != WEAPON_ZARC_INDEX_NONE) {
                if ((hand != 1 && entry->mdl_main != WEAPON_ZARC_INDEX_NONE) || (hand == 1 && entry->mdl_sub != WEAPON_ZARC_INDEX_NONE))
                    result = entry->anim_a;
            } else if (res_slot == 4 && entry->anim_b != WEAPON_ZARC_INDEX_NONE) {
                if ((hand != 1 && entry->mdl_main != WEAPON_ZARC_INDEX_NONE) || (hand == 1 && entry->mdl_sub != WEAPON_ZARC_INDEX_NONE))
                    result = entry->anim_b;
            }
        }
    }
    return result;
}
