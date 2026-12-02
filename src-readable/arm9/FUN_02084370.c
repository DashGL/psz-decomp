// FUN_02084370 - readable. matched: src/arm9/FUN_02084370.c
/* Lazily allocate and construct the 72-byte item parameter sub-table in the global slot. */
#include <psz_gameplay_v2.h>

void ItemParam_EnsureSubTable(void)
{
    if (!g_ItemParamGlobals->sub_table) {
        void *sub_tbl = psz_new(ITEM_PARAM_SUBTABLE_BYTES);
        if (sub_tbl)
            sub_tbl = Gp2_ItemParamSubTableCtor(sub_tbl);
        g_ItemParamGlobals->sub_table = sub_tbl;
    }
}
