// FUN_020afe00 - readable. matched: src/arm9/FUN_020afe00.c
/* Read a 16-bit shop UI parameter entry by index. */
#include <psz_shop_ui.h>

u32 ShopParam_GetHalfword(u32 table_idx)
{
    return g_ShopHalfParamTable[table_idx];
}
