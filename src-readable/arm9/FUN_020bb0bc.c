// FUN_020bb0bc - readable. matched: src/arm9/FUN_020bb0bc.c
/* Return the number of local wireless parent sessions found during scanning. */
#include <psz_engine.h>

s32 Wireless_GetParentCount(void)
{
    return g_WirelessMgr_G.parent_count;
}
