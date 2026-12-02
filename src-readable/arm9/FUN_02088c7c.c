// FUN_02088c7c - readable. matched: src/arm9/FUN_02088c7c.c
/* Return the singleton ItemInfoWin instance pointer. */
#include <psz_net.h>

extern ItemInfoWin *g_ItemInfoWin;

ItemInfoWin *ItemInfoWin_GetInstance(void)
{
    return g_ItemInfoWin;
}
