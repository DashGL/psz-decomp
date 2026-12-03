// FUN_020d8a2c - readable. matched: src/arm9/FUN_020d8a2c.c
/* Trigger an auxiliary server query by IP/port with the default ServerBrowser update flags. */
#include "psz_upper_v3.h"

s32 ServerBrowser_AuxUpdateIP(void *browser, s32 ip, s32 port, const void *via_master, s32 async, s32 full_update, s32 user_data)
{
    return ServerBrowser_AuxUpdateInternal(browser, ip, port, via_master, async, full_update, SB_AUX_UPDATE_DEFAULT_FLAGS, user_data);
}
