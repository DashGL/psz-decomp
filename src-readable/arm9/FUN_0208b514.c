// FUN_0208b514 - readable. matched: src/arm9/FUN_0208b514.c
/* Return the number of info window pages for an item category (0 -> 3, 1 -> 2, other -> 1). */
#include <psz_net.h>

s32 ItemInfoWin_GetPageCount(ItemInfoWin *win)
{
    switch (win->category) {
    case 0:
        return 3;
    case 1:
        return 2;
    default:
        return 1;
    }
}
