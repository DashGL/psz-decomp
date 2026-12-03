// FUN_020249d8 - readable. matched: src/arm9/FUN_020249d8.c
/* Run the DHCP hook, send duplicate-address ARP probes, and clear IP config on conflict. */
#include "psz_nns_arm_v4.h"

void CPSi_DhcpProbeAddress(void)
{
    u32 start_tick;

    g_CpsState4.dhcp_hook_fn();
    if (!g_CpsState4.my_ip)
        return;
    CPSi_SendArpRequest(g_CpsState4.my_ip);
    OS_Sleep4(CPS_ARP_PROBE_SLEEP_MS);
    CPSi_SendArpRequest(g_CpsState4.my_ip);
    start_tick = NNS4_TICK_TO_CPS(OS_GetTick4());
    while (g_CpsState4.link_is_up_fn() && NNS4_S32(NNS4_TICK_TO_CPS(OS_GetTick4()) - start_tick) < CPS_ARP_PROBE_TIMEOUT_TICKS) {
        if (g_CpsState4.ip_conflict_flag) {
            CPSi_ClearIpConfig(CPS_ARP_CONFLICT_REASON);
            return;
        }
        OS_Sleep4(CPS_ARP_PROBE_SLEEP_MS);
    }
}
