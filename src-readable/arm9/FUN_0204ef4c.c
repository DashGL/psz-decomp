// FUN_0204ef4c - readable. matched: src/arm9/FUN_0204ef4c.c
/* Compute a percentage-scaled, direct-override, or fixed battle modifier value. */
#include <psz_stage_v3.h>

s32 BattleMod_CalcScaledValue(const BattleModEntryV3 *entry, s32 base_value)
{
    u32 mod_flags = entry->flags;
    u32 mod_amount = mod_flags & BATTLE_MOD_AMOUNT_MASK;
    if (mod_flags & BATTLE_MOD_FLAG_PERCENT)
        return BATTLE_MOD_SCALE_PCT(base_value, mod_amount);
    if (!(mod_flags & BATTLE_MOD_FLAG_OVERRIDE))
        base_value = mod_amount;
    return base_value;
}
