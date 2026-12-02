// FUN_0204630c - readable. matched: src/arm9/FUN_0204630c.c
// Extracts the 10-bit bullet visual-effect ID from g_WeaponZarcTable for ranged weapon categories 8..13.

#include <psz_effect.h>

extern WeaponZarcRawWords g_WeaponZarcTable[][27];

u32 WeaponIdDB_GetBulletEffectId(void *ctx, const ItemIdKey *key) {
    u32 result = 0;
    WeaponZarcRawWords *entry = 0;
    ItemIdKey copy_a = *key;
    int cat = copy_a.bytes[1];

    if (Item_IsCategory(&copy_a, 0)) {
        enum { NOT_GUN = 0, IS_GUN = 1 } is_gun = NOT_GUN;
        if (cat >= 8 && cat <= 13)
            is_gun = IS_GUN;
        if (is_gun) {
            ItemIdKey copy_b = *key;
            int selector = Weapon_GetModelSelector(ctx, &copy_b);
            u32 flat_idx = WeaponIdDB_GetTierFlatIndex(cat, copy_a.bytes[3], selector);
            entry = &g_WeaponZarcTable[cat - 1][flat_idx];
        }
    }
    if (entry)
        result = (entry->hi << 2) >> 22;
    return result;
}
