// FUN_0204dbc4 - readable. matched: src/arm9/FUN_0204dbc4.c
/* Return 1 when a BattleItemKey's sub-category byte matches the given sub-category. */
#include <psz_combat.h>

s32 BattleItemKey_HasSubCategory(const BattleItemKey *item_key, u32 sub_category)
{
    BattleItemKey key_copy = *item_key;
    u8 expected = sub_category;

    return key_copy.sub_category == expected;
}
