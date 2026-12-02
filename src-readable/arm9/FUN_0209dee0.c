// FUN_0209dee0 - readable. matched: src/arm9/FUN_0209dee0.c
/* Initialize the text table manager, clear its slot cache, and open the base text table. */
#include <psz_ui_v3.h>

TextTableMgr *TextTableMgr_Ctor(TextTableMgr *mgr)
{
    TextTable *table;

    mgr->base_table = 0;
    mgr->primary_table = 0;
    mgr->archive = 0;
    mgr->active_slot = TEXT_TABLE_MGR_SLOT_NONE;
    crt_clear(mgr->slot_cache, TEXT_TABLE_MGR_SLOT_CLEAR_BYTES);
    mgr->cache_state = 0;
    mgr->group_limits[0] = TEXT_TABLE_MGR_DEFAULT_A;
    mgr->group_limits[1] = TEXT_TABLE_MGR_DEFAULT_A;
    mgr->group_limits[2] = TEXT_TABLE_MGR_DEFAULT_C;
    mgr->group_limits[3] = TEXT_TABLE_MGR_DEFAULT_A;
    table = psz_new(ITEM_TEXT_CACHE_BYTES);
    if (table)
        table = TextTable_Ctor(table, g_TextMgrBasePath);
    mgr->base_table = table;
    return mgr;
}
