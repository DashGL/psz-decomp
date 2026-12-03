// FUN_02027a50 - readable. matched: src/arm9/FUN_02027a50.c
/* Shut down SOCL: drain pending sockets, free command packet pool, clean up CPS, and clear config. */
#include "psz_nns_arm_v3.h"

s32 SOCL_Cleanup(void)
{
    s32 status;

    if (!g_SoclCachedHostIpV3)
        g_SoclCachedHostIpV3 = g_CpsMyIpV3;
    while (SOCLi_CleanupStep() == SOCL_ERR_EINPROGRESS)
        OS_Sleep(SOCL_CLEANUP_SLEEP_MS);
    status = SOCLi_CleanupCommandPacketPool();
    if (status >= 0) {
        CPS_Cleanup();
        CPSi_SetHostConfigFlag(0);
        if (!g_SoclConfig->use_external_lan_buf)
            g_SoclConfig->free_fn(g_SoclLanWork[7]);
        g_SoclConfig = 0;
    }
    return status;
}
