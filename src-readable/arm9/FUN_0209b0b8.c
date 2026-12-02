// FUN_0209b0b8 - readable. matched: src/arm9/FUN_0209b0b8.c
/* Destroy the loot drop manager's active drop table via its virtual destructor and clear auxiliary state. */
#include <psz_ui_v5.h>

void LootDropMgr_ReleaseActiveTable(LootDropMgr *mgr)
{
    LootActiveTable *table = mgr->active_table;

    if (table) {
        LootActiveTable_DeletePtr(table);
        mgr->active_table = 0;
    }
    mgr->aux_a = 0;
    mgr->aux_b = 0;
    mgr->aux_c = 0;
}
