// FUN_02021a08 - readable. matched: src/arm9/FUN_02021a08.c
/* Resolve an IPv4 address to local, broadcast, or cached ARP MAC address under IRQ lock. */
#include "psz_nns_arm_v4.h"

void *CPSi_LookupArpCache(u32 target_ip)
{
    u32 slot_idx;
    OSIntrMode irq_state = OS_DisableInterrupts();
    void *found_mac = 0;

    if (target_ip == CPS_IPV4_LOOPBACK_V4 || target_ip == g_CpsState4.my_ip)
        found_mac = g_CpsLocalMac;
    else if (CPSi_IsSubnetBroadcastIp4(target_ip) || CPSi_IsMulticastIp4(target_ip))
        found_mac = NNS4_PTR(k_CpsBroadcastMac);
    else {
        CpsArpEntry4 *entry = g_CpsArpCache;

        for (slot_idx = 0; slot_idx < CPS_ARP_CACHE_SLOTS; slot_idx++, entry++) {
            if (target_ip == entry->ip) {
                u16 now_tick = NNS4_TICK_TO_CPS_U16(OS_GetTick4());

                g_CpsArpCache[slot_idx].timestamp = now_tick;
                found_mac = g_CpsArpCache[slot_idx].mac;
                break;
            }
        }
    }
    OS_RestoreInterrupts(irq_state);
    return found_mac;
}
