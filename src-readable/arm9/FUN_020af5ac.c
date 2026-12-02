// FUN_020af5ac - readable. matched: src/arm9/FUN_020af5ac.c
/* Reset a two-word shop UI cursor/coordinate pair to zero. */
#include <psz_shop_ui.h>

void ShopUi_ClearCursorPair(void *unused_ctx, ShopPairS32 *out_pair)
{
    out_pair->first = 0;
    out_pair->second = 0;
}
