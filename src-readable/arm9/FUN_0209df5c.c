// FUN_0209df5c - readable. matched: src/arm9/FUN_0209df5c.c
/* Release secondary and primary text table resources and destroy the base text table. */
#include <psz_ui_v3.h>

TextTableMgr *TextTableMgr_Dtor(TextTableMgr *mgr)
{
    TextTable *base_tbl;

    TextTableMgr_ReleaseSecondary(mgr);
    TextTableMgr_ReleasePrimary(mgr);
    base_tbl = mgr->base_table;
    if (base_tbl)
        UIV3_DELETE_WITH_DTOR(base_tbl, TextTable_Dtor);
    return mgr;
}
