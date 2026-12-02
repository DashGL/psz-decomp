// FUN_020b6800 - readable. matched: src/arm9/FUN_020b6800.c
/* Extract the 7-bit Hit stat bonus from a Mag item descriptor. */
#include <psz_engine_v2.h>

u32 MagStat_GetHitBonus(void *ctx, const MagItemDesc *mag)
{
    if (mag->main_kind == ITEM_CATEGORY_MAG_MAIN && mag->sub_kind == ITEM_CATEGORY_MAG_SUB)
        return ENG2_EXTRACT_S32_BITS(mag->stat_word0, MAG_HIT_MASK, MAG_HIT_SHIFT);
    return 0;
}
