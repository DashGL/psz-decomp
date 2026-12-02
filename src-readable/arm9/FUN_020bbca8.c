// FUN_020bbca8 - readable. matched: src/arm9/FUN_020bbca8.c
/* Return non-zero if the global WirelessManager send slot is ready for transmission. */
#include <psz_engine_ext.h>

s32 Wireless_IsSendReady(void)
{
    return g_WirelessMgrExt_G.send_ready;
}
