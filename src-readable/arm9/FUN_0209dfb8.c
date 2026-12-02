// FUN_0209dfb8 - readable. matched: src/arm9/FUN_0209dfb8.c
/* Lazily allocate and open the primary text table on the text table manager. */
#include <psz_ui_v3.h>

void TextTableMgr_EnsurePrimary(TextTableMgr *mgr)
{
    if (!mgr->primary_table) {
        TextTable *table = psz_new(ITEM_TEXT_CACHE_BYTES);

        if (table)
            table = TextTable_Ctor(table, g_TextMgrPrimaryPath);
        mgr->primary_table = table;
    }
}
