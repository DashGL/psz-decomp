// FUN_020b68bc - readable. matched: src/arm9/FUN_020b68bc.c
/* Return the unit bonus kind for lane slot_idx (offsetting non-zero lane 2 by 44). */
#include <psz_engine_v2.h>

u32 UnitRecord_GetBonusKind(UnitBonusRecord *rec, s32 slot_idx)
{
    if (slot_idx == 2) {
        u32 hi_kind = rec->hi_kind;
        if (hi_kind)
            return hi_kind + WEAPON_BONUS_SLOT2_OFFSET;
        return 0;
    }
    return rec->slot_kinds[slot_idx];
}
