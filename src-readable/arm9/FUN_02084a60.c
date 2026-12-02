// FUN_02084a60 - readable. matched: src/arm9/FUN_02084a60.c
/* Check whether add_count can be added to a stackable item without exceeding max_stack. */
#include <psz_save.h>

s32 SaveItem_CanAddQuantity(const SaveItemKey *item, s32 add_count, s32 max_stack)
{
    SaveItemKey limit_key;
    SaveItemKey meseta_key;

    if (SaveItem_IsStackable(item)) {
        meseta_key = *item;
        if (SaveItem_HasCategory(&meseta_key, ITEM_CAT_MESETA))
            return 1;
        limit_key = *item;
        if (max_stack == ITEM_STACK_LIMIT_DEFAULT)
            max_stack = SaveItem_GetStackLimit(&limit_key);
        return add_count + SaveItem_GetStackCount(item) <= max_stack;
    }
    return 0;
}
