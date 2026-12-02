// FUN_02084900 - readable. matched: src/arm9/FUN_02084900.c
/* Return 1 if an item supports stacked quantities (general item with stack_limit > 1,
 * where 0 means 99, or a direct-quantity category 4 item). */
#include <psz_item.h>

int Item_IsStackable(const ItemDesc *item)
{
    if (Item_HasCategory(item, ITEM_CAT_GENERAL)) {
        GeneralItemRecord *rec = ItemParamDB_GetGeneralRecord(item);
        if (rec) {
            int limit = rec->stack_limit;
            if (!limit)
                limit = ITEM_DEFAULT_STACK_LIMIT;
            if (limit > 1)
                return 1;
            return 0;
        }
    } else if (Item_HasCategory(item, ITEM_CAT_MESETA))
        return 1;
    return 0;
}
