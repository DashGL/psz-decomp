// FUN_020bb37c - readable. matched: src/arm9/FUN_020bb37c.c
/* Store the wireless status flag word in the global WirelessManager. */
#include <psz_engine_ext.h>

void Wireless_SetStatusFlag(s32 flag_val)
{
    g_WirelessMgrExt_G.status_flag = flag_val;
}
