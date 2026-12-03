// FUN_02021bd4 - readable. matched: src/arm9/FUN_02021bd4.c
/* Send ARP requests for target_ip and poll the ARP cache until resolved or retries expire. */
#include "psz_nns_arm_v3.h"

s32 CPSi_ResolveArpWait(u32 target_ip)
{
    u32 retry;
    u32 poll;

    for (retry = 0; retry < CPS_ARP_MAX_RETRIES; retry++) {
        CPSi_SendArpRequest(target_ip);
        for (poll = 0; poll < CPS_ARP_POLL_ITERS; poll++) {
            if (!g_CpsStateDat.my_ip)
                return 0;
            OS_Sleep(CPS_ARP_POLL_SLEEP_MS);
            {
                s32 arp_entry = CPSi_LookupArpCache(target_ip);
                if (arp_entry)
                    return arp_entry;
            }
        }
    }
    return 0;
}
