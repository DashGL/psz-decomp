// FUN_020c072c - readable. matched: src/arm9/FUN_020c072c.c
/* Return the address of the global Wi-Fi friend table. */
#include <psz_engine_ext.h>

void *WifiRoster_GetFriendTablePtr(void)
{
    return &g_WifiFriendTable;
}
