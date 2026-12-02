// FUN_020c0700 - readable. matched: src/arm9/FUN_020c0700.c
/* Clear the global WifiRoster singleton pointer and return the receiver. */
#include <psz_engine_ext.h>

void *WifiRoster_Dtor(void *roster)
{
    g_WifiRosterInstance = 0;
    return roster;
}
