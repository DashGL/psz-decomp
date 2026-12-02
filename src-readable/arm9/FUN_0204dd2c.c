// FUN_0204dd2c - readable. matched: src/arm9/FUN_0204dd2c.c
/* Pack a new element level into bits 13..17 of a BattleItemEntry when eligible. */
#include <psz_combat.h>

s32 BattleItem_SetElementLevel(BattleItemEntry *item, u32 elem_lvl)
{
    if (BattleItem_CanSetElementLevel(item)) {
        item->attr_flags = (item->attr_flags & BATTLE_ITEM_ELEM_LVL_CLEAR_MASK) |
                           (elem_lvl << BATTLE_ITEM_ELEM_LVL_SHIFT);
        return 1;
    }
    return 0;
}
