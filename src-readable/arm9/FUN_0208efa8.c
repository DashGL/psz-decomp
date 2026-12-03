// FUN_0208efa8 - readable. matched: src/arm9/FUN_0208efa8.c
/* Resolve a resource payload address from the 17-category table-of-tables by category, group, and item index. */
#include "psz_game_v8.h"

u32 ResourceTable_LookupEntry(u32 **category_tables, int category_idx, int group_idx, int item_idx)
{
    if (category_idx >= 0 && category_idx < G8_RES_CATEGORY_COUNT) {
        u32 *sub_tbl = G8_DEREF_U32_PTR(category_tables[category_idx]);
        if (!sub_tbl)
            return 0;
        return G8_RES_ENTRY_ADDR(sub_tbl, group_idx, item_idx);
    }
    return 0;
}
