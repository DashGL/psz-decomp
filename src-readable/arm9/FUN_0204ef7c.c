// FUN_0204ef7c - readable. matched: src/arm9/FUN_0204ef7c.c
/* Evaluate the secondary extended branch of a packed 16-bit battle stat modifier entry. */
#include <psz_stage_v3.h>

s32 BattleMod_EvalSecondary(const BattleModEntryV3 *entry, s32 base_value)
{
    u32 mod_flags = entry->flags;
    if ((mod_flags & BATTLE_MOD_FLAG_EXTENDED) && (mod_flags & BATTLE_MOD_FLAG_SECONDARY))
        return BattleMod_CalcScaledValue(entry, base_value);
    return 0;
}
