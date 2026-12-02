// FUN_020afdf4 - readable. matched: src/arm9/FUN_020afdf4.c
/* Read a 32-bit shop UI parameter entry by index. */
#include <psz_shop_ui.h>

u32 ShopParam_GetWord(u32 table_idx)
{
    return g_ShopWordParamTable[table_idx];
}
