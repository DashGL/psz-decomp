// FUN_0204db98 - readable. matched: src/arm9/FUN_0204db98.c
/* Return 1 when a BattleItemKey's category byte matches the given category. */
#include <psz_combat.h>

s32 BattleItemKey_HasCategory(const BattleItemKey *item_key, u32 category)
{
    BattleItemKey key_copy = *item_key;
    u8 expected = category;

    return key_copy.category == expected;
}
