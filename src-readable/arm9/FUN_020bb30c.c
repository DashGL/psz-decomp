// FUN_020bb30c - readable. matched: src/arm9/FUN_020bb30c.c
/* Return the current state/mode of the local wireless manager. */
#include <psz_engine.h>

s32 Wireless_GetMode(void)
{
    return g_WirelessMgr_G.current_mode;
}
