// FUN_0204dd04 - readable. matched: src/arm9/FUN_0204dd04.c
/* Return whether an item key is a non-Mag weapon eligible for element level upgrade. */
#include <psz_stage_v3.h>

s32 BattleItem_CanSetElementLevel(const BattleItemKeyV3 *item_key)
{
    s32 eligible = 0;
    if (BattleItemKey_HasCategoryV3(item_key, BATTLE_ITEM_CAT_WEAPON)
        && !BattleItemKey_HasSubCategoryV3(item_key, BATTLE_ITEM_SUB_MAG)
        && item_key->elem_level <= BATTLE_ITEM_MAX_ELEM_LEVEL)
        eligible = 1;
    return eligible;
}
