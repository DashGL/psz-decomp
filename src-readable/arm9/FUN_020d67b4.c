// FUN_020d67b4 - readable. matched: src/arm9/FUN_020d67b4.c
/* Cache up to five local IPv4 addresses from the host table for QR2 responses. */
#include "psz_upper_v5.h"

void Qr2_CacheLocalIps(void)
{
    GsHostent *host_info = GsSocket_GetLocalHost();
    if (host_info) {
        s32 addr_idx = 0;
        g_Qr2LocalIpCount = 0;
        do {
            GsIpv4Addr *addr_entry = host_info->addr_list[addr_idx];
            if (!addr_entry)
                break;
            g_Qr2LocalIpCache[addr_idx].octets[0] = addr_entry->bytes.octets[0];
            g_Qr2LocalIpCache[addr_idx].octets[1] = addr_entry->bytes.octets[1];
            g_Qr2LocalIpCache[addr_idx].octets[2] = addr_entry->bytes.octets[2];
            g_Qr2LocalIpCache[addr_idx].octets[3] = addr_entry->bytes.octets[3];
            addr_idx++;
            g_Qr2LocalIpCount = addr_idx;
        } while (addr_idx < QR2_LOCAL_IP_CACHE_MAX);
    }
}
