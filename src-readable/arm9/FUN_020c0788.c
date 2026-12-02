// FUN_020c0788 - readable. matched: src/arm9/FUN_020c0788.c
/* Return the address of the global Wi-Fi roster status block. */
#include <psz_engine_ext.h>

void *WifiRoster_GetStatusBlockPtr(void)
{
    return g_WifiStatusBlock;
}
