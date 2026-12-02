// FUN_02084758 - readable. matched: src/arm9/FUN_02084758.c
/* Look up an item attribute/element table byte via group/column mapping. */
#include <psz_item.h>

#define g_ItemGroupColMap   DAT_020f2fd8
#define g_ItemElementTable  DAT_020f3010
extern s8 DAT_020f2fd8[];
extern u8 DAT_020f3010[][7];

u32 Item_GetElementTableEntry(u32 row, u32 group, u32 column)
{
    return g_ItemElementTable[row][g_ItemGroupColMap[column + group * 3]];
}
