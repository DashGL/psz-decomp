// FUN_0209cbb8 - readable. matched: src/arm9/FUN_0209cbb8.c
/* Read a 1-based entry from an extended item text category bank when the cache is active. */
#include <psz_ui_v3.h>

s32 ItemText_ReadCategoryEntry(void *out_buf, s32 category, s32 one_based_idx)
{
    TextTable *cache = g_ItemTextCache;

    if (cache)
        return TextTable_ReadEntry(cache, out_buf, ITEM_TEXT_MAX_LEN, category + ITEM_TEXT_BANK_EXTRA_BASE, one_based_idx - 1);
    return 0;
}
