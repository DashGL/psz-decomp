// FUN_0204daec - readable. matched: src/arm9/FUN_0204daec.c
/* Return 1 when a weapon or armor item's packed grind level has reached its table max grind. */
#include <psz_combat.h>

s32 BattleItem_IsGrindAtLimit(BattleItemEntry *item)
{
    s32 at_limit = 0;
    s32 max_grind = COMBAT_INVALID_INDEX;
    s32 grind_lvl;

    if (item->key.category == BATTLE_ITEM_CAT_WEAPON) {
        BattleItemKey key_copy = item->key;
        WeaponGrindRec *weapon_rec = CombatItemDB_GetWeaponGrindRec(&key_copy);

        if (weapon_rec)
            max_grind = weapon_rec->max_grind;
    } else if (item->key.category == BATTLE_ITEM_CAT_ARMOR) {
        BattleItemKey key_copy = item->key;
        ArmorGrindRec *armor_rec = CombatItemDB_GetArmorGrindRec(&key_copy);

        if (armor_rec)
            max_grind = armor_rec->max_grind;
    }
    grind_lvl = BATTLE_ITEM_GET_GRIND(item);
    if (max_grind >= 0 && grind_lvl >= max_grind)
        at_limit = 1;
    return at_limit;
}
