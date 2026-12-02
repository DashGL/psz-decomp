// FUN_020b6170 - readable. matched: src/arm9/FUN_020b6170.c
/* Return the equipment bonus kind for primary (mode 0) or secondary offset slot (mode 1). */
#include <psz_engine_v2.h>

u32 EquipBonus_GetKind(EquipBonusRecord *rec, s32 slot_mode)
{
    if (slot_mode == 1) {
        u32 hi_val = rec->bonus_hi;
        if (hi_val)
            return hi_val + EQUIP_BONUS_HI_OFFSET;
        return 0;
    }
    return rec->primary_kind;
}
