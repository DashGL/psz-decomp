// FUN_02023e84 - readable. matched: src/arm9/FUN_02023e84.c
/* Allocate the next unused ephemeral port in [1024, 5000) across active CPS sockets. */
#include "psz_nns_arm_v4.h"

u16 CPSi_AllocEphemeralPort(void)
{
    s32 in_use;
    CpsOsThread4 *thread;

    do {
        in_use = 0;
        g_CpsState4.ephemeral_port++;
        if (g_CpsState4.ephemeral_port < CPS_EPHEMERAL_PORT_MIN ||
            g_CpsState4.ephemeral_port >= CPS_EPHEMERAL_PORT_MAX)
            g_CpsState4.ephemeral_port = CPS_EPHEMERAL_PORT_MIN;
        for (thread = g_OsThreadInfo4.list; thread; thread = thread->next) {
            CpsSoc4 *soc = thread->cps_soc;

            if (soc && soc->owner_thread && soc->local_port == g_CpsState4.ephemeral_port) {
                in_use = 1;
                break;
            }
        }
    } while (in_use);
    return g_CpsState4.ephemeral_port;
}
