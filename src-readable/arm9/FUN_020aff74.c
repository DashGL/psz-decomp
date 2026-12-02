// FUN_020aff74 - readable. matched: src/arm9/FUN_020aff74.c
/* Copy a 772-byte row payload into the wrapped slot of the shop scroll log. */
#include <psz_ui_v2.h>

void ShopScrollLog_CopyEntry(ShopScrollLog *scroll_log, s32 row_idx, const void *src_row)
{
    void *target_row = ShopScrollList_GetWrappedRow(scroll_log, row_idx);

    MI_CpuCopyFast(src_row, target_row, SHOP_SCROLL_ROW_BYTES);
}
