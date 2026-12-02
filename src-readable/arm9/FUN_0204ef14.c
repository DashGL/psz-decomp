// FUN_0204ef14 - readable. matched: src/arm9/FUN_0204ef14.c
/* Evaluate the primary branch of a packed 16-bit battle stat modifier entry. */
#include <psz_stage_v3.h>

s32 BattleMod_EvalPrimary(const BattleModEntryV3 *entry, s32 base_value)
{
    u32 mod_flags = entry->flags;
    if (mod_flags & BATTLE_MOD_FLAG_EXTENDED) {
        if (!(mod_flags & BATTLE_MOD_FLAG_SECONDARY))
            return BattleMod_CalcScaledValue(entry, base_value);
    } else {
        if (mod_flags & BATTLE_MOD_FLAG_OVERRIDE)
            return base_value;
        if (mod_flags & BATTLE_MOD_FLAG_PERCENT)
            return base_value / 2;
    }
    return 0;
}
