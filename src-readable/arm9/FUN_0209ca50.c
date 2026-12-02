// FUN_0209ca50 - readable. matched: src/arm9/FUN_0209ca50.c
/* Look up an item description string from the global item text cache into the caller buffer. */
#include <psz_ui_v3.h>

s32 ItemText_ReadDesc(void *out_buf, const ItemDescKey *desc)
{
    TextTable *cache = g_ItemTextCache;

    if (cache) {
        s32 bank_id = ItemText_ResolveBankId(desc);

        if (bank_id >= 0) {
            s32 entry_idx = bank_id == ITEM_TEXT_BANK_MAG ? desc->tier_id : desc->item_id;

            return TextTable_ReadEntry(g_ItemTextCache, out_buf, ITEM_TEXT_MAX_LEN, bank_id, entry_idx);
        }
    }
    return 0;
}
