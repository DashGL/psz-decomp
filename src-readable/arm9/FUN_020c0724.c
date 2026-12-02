// FUN_020c0724 - readable. matched: src/arm9/FUN_020c0724.c
/* Return the address of the global DWC user data block. */
#include <psz_engine_ext.h>

void *WifiRoster_GetUserDataPtr(void)
{
    return g_WifiUserDataBlock;
}
