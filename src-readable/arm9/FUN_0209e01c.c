// FUN_0209e01c - readable. matched: src/arm9/FUN_0209e01c.c
/* Destroy and free the primary TextTableObj owned by TextTableMgr and clear its pointer. */
#include <psz_net_ext.h>

void TextTableMgr_ReleasePrimary(TextTableMgrExt *mgr)
{
    TextTableObj *table_obj = mgr->primary_table;

    if (table_obj) {
        if (table_obj) {
            TextTable_Dtor(table_obj);
            psz_delete(table_obj);
        }
        mgr->primary_table = 0;
    }
}
