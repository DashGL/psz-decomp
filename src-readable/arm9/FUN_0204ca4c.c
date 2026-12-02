// FUN_0204ca4c - readable. matched: src/arm9/FUN_0204ca4c.c
/* Return 1 when a BattleItemKey's subtype byte matches the given subtype. */
#include <psz_combat.h>

s32 BattleItemKey_MatchesSubtype(const BattleItemKey *item_key, u32 subtype)
{
    u8 target_sub = subtype;

    if (item_key->subtype == target_sub)
        return 1;
    return 0;
}
