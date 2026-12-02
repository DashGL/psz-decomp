// FUN_0209a908 - readable. matched: src/arm9/FUN_0209a908.c
/* Reload the WorldEventMgr when its signed tick counter is negative, then decrement the counter. */
#include <psz_net_ext.h>

void WorldEventMgr_TickCounter(WorldEventMgrExt *mgr)
{
    if (NET_EXT_S32(mgr->tick_counter) < 0)
        WorldEventMgr_Reload(mgr);
    mgr->tick_counter--;
}
