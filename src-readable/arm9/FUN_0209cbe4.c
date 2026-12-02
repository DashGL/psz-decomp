// FUN_0209cbe4 - readable. matched: src/arm9/FUN_0209cbe4.c
/* Read a 1-based entry from the primary extended item text bank when the index is valid. */
#include <psz_ui_v3.h>

s32 ItemText_ReadPrimaryEntry(void *out_buf, s32 one_based_idx)
{
    s32 entry_idx = one_based_idx - 1;

    if (entry_idx >= 0) {
        TextTable *cache = g_ItemTextCache;

        if (cache)
            return TextTable_ReadEntry(cache, out_buf, ITEM_TEXT_MAX_LEN, ITEM_TEXT_BANK_EXTRA_BASE, entry_idx);
    }
    return 0;
}
