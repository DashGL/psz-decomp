// FUN_02084778 - readable. matched: src/arm9/FUN_02084778.c
/* Look up a 14-byte entry in the 165-entry item/set-bonus table (15 per group). */
#include <psz_item.h>

#define g_ItemSetBonusTable DAT_020f33b0
extern u8 DAT_020f33b0[];

void *Item_GetSetBonusEntry(int group, int number)
{
    int idx = (number - 1) + 15 * group;

    if (idx < 0 || idx >= 165)
        idx = 0;
    return g_ItemSetBonusTable + 14 * idx;
}
