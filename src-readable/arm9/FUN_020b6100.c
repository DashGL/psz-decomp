// FUN_020b6100 - readable. matched: src/arm9/FUN_020b6100.c
/* Extract the 7-bit Power stat bonus from a Mag item descriptor. */
#include <psz_engine_v2.h>

u32 MagStat_GetPowerBonus(void *ctx, const MagItemDesc *mag)
{
    if (mag->main_kind == ITEM_CATEGORY_MAG_MAIN && mag->sub_kind == ITEM_CATEGORY_MAG_SUB)
        return ENG2_EXTRACT_S32_BITS(mag->stat_word0, MAG_POWER_MASK, MAG_POWER_SHIFT);
    return 0;
}
