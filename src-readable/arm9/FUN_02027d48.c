// FUN_02027d48 - readable. matched: src/arm9/FUN_02027d48.c
/* Return the local IPv4 address, yielding briefly while DHCP acquisition is in progress. */
#include <psz_nns_arm_v2.h>

u32 SOCL_GetHostID(void)
{
    u32 host_ip = g_CpsMyIpAddr;

    if (host_ip == 0) {
        if ((g_SoclLinkState & SOCL_STATE_MASK) == SOCL_STATE_CONNECTING && OS_GetProcMode() != OS_PROCMODE_IRQ)
            OS_Sleep(SOCL_HOSTID_POLL_MS);
    } else if (g_SoclCachedHostIp == 0)
        g_SoclCachedHostIp = host_ip;
    return g_CpsMyIpAddr;
}
