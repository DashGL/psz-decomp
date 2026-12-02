// FUN_020b0244 - readable. matched: src/arm9/FUN_020b0244.c
/* Return 1 if item key resolves to the empty sentinel (~0u), otherwise 0. */
#include <psz_shop_ui.h>

int ItemKey_IsEmpty(const ItemKey4 *key)
{
    if (ItemKey_ResolveId(key) == ITEM_KEY_EMPTY_ID)
        return 1;
    return 0;
}
