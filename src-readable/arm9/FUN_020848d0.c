// FUN_020848d0 - readable. matched: src/arm9/FUN_020848d0.c
/* Look up the 3-column item group index mapping in D_020f2fd8. */
#include <psz_item.h>

#define g_ItemGroupColMap D_020f2fd8
extern s8 D_020f2fd8[];

int Item_GetGroupColumn(int group, int column)
{
    return g_ItemGroupColMap[3 * group + column];
}
