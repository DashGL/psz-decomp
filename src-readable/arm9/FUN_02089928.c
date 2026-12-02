// FUN_02089928 - readable. matched: src/arm9/FUN_02089928.c
/* Extract one of the five packed 7-bit weapon attribute percentages (1..5) from packed item words. */
#include <psz_net.h>

s32 ItemAttr_GetPercent(ItemAttrWords *item_words, u32 attr_slot)
{
    s32 percent = 0;

    switch (attr_slot) {
    case 0:
        break;
    case 1:
        percent = (item_words->attr_lo & (ITEM_ATTR_MASK_7BIT << ITEM_ATTR_SHIFT_NATIVE)) >> ITEM_ATTR_SHIFT_NATIVE;
        break;
    case 2:
        percent = (item_words->attr_lo & (ITEM_ATTR_MASK_7BIT << ITEM_ATTR_SHIFT_ABEAST)) >> ITEM_ATTR_SHIFT_ABEAST;
        break;
    case 3:
        percent = (item_words->attr_lo & (ITEM_ATTR_MASK_7BIT << ITEM_ATTR_SHIFT_MACHINE)) >> ITEM_ATTR_SHIFT_MACHINE;
        break;
    case 4:
        percent = ((item_words->attr_hi & (ITEM_ATTR_MASK_7BIT << ITEM_ATTR_SHIFT_DARK)) >> ITEM_ATTR_SHIFT_DARK) & ITEM_ATTR_MASK_7BIT;
        break;
    case 5:
        percent = (item_words->attr_hi & (ITEM_ATTR_MASK_7BIT << ITEM_ATTR_SHIFT_HIT)) >> ITEM_ATTR_SHIFT_HIT;
        break;
    }
    return percent;
}
