// FUN_020b67c0 - readable. matched: src/arm9/FUN_020b67c0.c
/* Decode the 5-bit weapon bonus kind at slot_idx, offsetting non-zero slot 2 kinds by 44. */
#include <psz_engine_v2.h>

u32 WeaponBonus_GetKind(WeaponBonusRecord *rec, s32 slot_idx)
{
    u32 kind_val = ENG2_WEAPON_BONUS_BITS(rec->packed_kinds, slot_idx);

    if (slot_idx == 2 && kind_val)
        kind_val += WEAPON_BONUS_SLOT2_OFFSET;
    return kind_val;
}
