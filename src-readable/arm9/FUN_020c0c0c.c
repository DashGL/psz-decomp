// FUN_020c0c0c - readable. matched: src/arm9/FUN_020c0c0c.c
/* Return the global WifiRoster singleton instance pointer. */
#include <psz_engine_ext.h>

void *WifiRoster_GetInstance(void)
{
    return g_WifiRosterInstance;
}
