// FUN_020af5b4 - readable. matched: src/arm9/FUN_020af5b4.c
/* Return the global shop UI entry count. */
#include <psz_shop_ui.h>

int ShopUi_GetEntryCount(void *unused_ctx)
{
    return ShopUi_QueryGlobalCount();
}
