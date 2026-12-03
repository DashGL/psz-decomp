// FUN_02021c44 - readable. matched: src/arm9/FUN_02021c44.c
/* Update an existing ARP cache entry or insert into an empty/oldest slot when allowed. */
#include "psz_nns_arm_v4.h"

void CPSi_UpdateArpCache(const void *mac_addr, u32 ip_addr, s32 allow_insert)
{
    u16 cur_tick;
    u32 slot_idx;

    if (ip_addr == CPS_IPV4_LOOPBACK_V4 || ip_addr == g_CpsState4.my_ip)
        return;
    if (!CPSi_IsLocalSubnetIp4(ip_addr))
        return;
    if (CPSi_IsMulticastIp4(ip_addr))
        return;
    cur_tick = NNS4_TICK_TO_CPS_U16(OS_GetTick4());
    for (slot_idx = 0; slot_idx < CPS_ARP_CACHE_SLOTS; slot_idx++) {
        if (ip_addr == g_CpsArpCache[slot_idx].ip) {
            g_CpsArpCache[slot_idx].timestamp = cur_tick;
            MI_CpuCopy8(mac_addr, g_CpsArpCache[slot_idx].mac, CPS_ETH_MAC_BYTES);
            return;
        }
    }
    if (allow_insert) {
        u32 evict_idx;
        u16 max_age = 0;

        evict_idx = 0;
        for (slot_idx = 0; slot_idx < CPS_ARP_CACHE_SLOTS; slot_idx++) {
            s32 entry_age;

            if (!g_CpsArpCache[slot_idx].ip) {
                evict_idx = slot_idx;
                break;
            }
            entry_age = cur_tick - g_CpsArpCache[slot_idx].timestamp;
            if (NNS4_S32(max_age) < NNS4_S16(entry_age)) {
                evict_idx = slot_idx;
                max_age = NNS4_U16(entry_age);
            }
        }
        g_CpsArpCache[evict_idx].ip = ip_addr;
        MI_CpuCopy8(mac_addr, g_CpsArpCache[evict_idx].mac, CPS_ETH_MAC_BYTES);
        g_CpsArpCache[evict_idx].timestamp = cur_tick;
    }
}
