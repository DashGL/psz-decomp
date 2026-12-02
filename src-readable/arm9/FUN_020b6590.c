// FUN_020b6590 - readable. matched: src/arm9/FUN_020b6590.c
/* Extract the 7-bit Mind stat bonus from a Mag item descriptor. */
#include <psz_engine_v2.h>

u32 MagStat_GetMindBonus(void *ctx, const MagItemDesc *mag)
{
    if (mag->main_kind == ITEM_CATEGORY_MAG_MAIN && mag->sub_kind == ITEM_CATEGORY_MAG_SUB)
        return ENG2_EXTRACT_S32_BITS(mag->stat_word1, MAG_MIND_MASK, MAG_MIND_SHIFT);
    return 0;
}
