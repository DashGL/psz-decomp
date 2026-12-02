// FUN_0204db60 - readable. matched: src/arm9/FUN_0204db60.c
/* Return 1 when a non-Mag weapon is at max grind and not yet grind-locked. */
#include <psz_combat.h>

s32 BattleItem_CanSpecialGrind(BattleItemEntry *item)
{
    if (BattleItemKey_HasCategory(&item->key, BATTLE_ITEM_CAT_WEAPON) &&
        !BattleItemKey_HasSubCategory(&item->key, COMBAT_WEAPON_SUBCAT_MAG) &&
        BattleItem_IsGrindAtLimit(item) &&
        !BATTLE_ITEM_IS_GRIND_LOCKED(item))
        return 1;
    return 0;
}
