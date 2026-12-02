// FUN_020b68d8 - readable. matched: src/arm9/FUN_020b68d8.c
/* Fetch the raw bonus modifier for lane slot_idx and map it through the bonus value table. */
#include <psz_engine_v2.h>

s32 UnitRecord_GetBonusValue(UnitBonusRecord *rec, s32 slot_idx)
{
    s32 raw_mod;

    if (slot_idx == 2)
        raw_mod = rec->slot2_value;
    else
        raw_mod = rec->slot_values[slot_idx];
    return ItemDB_MapBonusValue(UnitRecord_GetBonusKind(rec, slot_idx), raw_mod);
}
