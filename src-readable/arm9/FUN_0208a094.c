// FUN_0208a094 - readable. matched: src/arm9/FUN_0208a094.c
/* Sum the four packed 7-bit attribute percentages from an item's attribute words. */
#include <psz_net.h>

s32 ItemAttr_GetTotalPercent(ItemAttrWords *item_words)
{
    s32 attr_hi = (item_words->attr_hi & ITEM_ATTR_RAW_MASK_HI) >> ITEM_ATTR_RAW_SHIFT_HI;
    s32 attr_native = (item_words->attr_lo & ITEM_ATTR_RAW_MASK_NATIVE) >> ITEM_ATTR_SHIFT_NATIVE;
    s32 attr_abeast = (item_words->attr_lo & ITEM_ATTR_RAW_MASK_ABEAST) >> ITEM_ATTR_SHIFT_ABEAST;
    s32 attr_machine = (item_words->attr_lo & ITEM_ATTR_RAW_MASK_MACHINE) >> ITEM_ATTR_SHIFT_MACHINE;

    return attr_hi + (attr_machine + (attr_native + attr_abeast));
}
