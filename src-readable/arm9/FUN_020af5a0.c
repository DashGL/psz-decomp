// FUN_020af5a0 - readable. matched: src/arm9/FUN_020af5a0.c
/* Forward a shop UI entry lookup by index to the global table query helper. */
#include <psz_shop_ui.h>

void *ShopUi_GetEntryByIndex(void *unused_ctx, int entry_idx)
{
    return ShopUi_QueryEntryByIndex(entry_idx);
}
