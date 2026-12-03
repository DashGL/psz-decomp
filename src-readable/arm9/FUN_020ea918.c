// FUN_020ea918 - readable. matched: src/arm9/FUN_020ea918.c
/* Validate a Wi-Fi AP NVRAM slot's type, SSID, static IPv4/netmask, and DNS fields. */
#include "psz_upper_v6.h"

s32 DwcConfig_ValidateConnectionSlot(DwcNvramApSlot *slot)
{
    u32 netmask;
    if (slot->ap_type == DWC_NVRAM_AP_UNUSED_MARKER)
        return 1;
    if (slot->ap_type > DWC_NVRAM_AP_MAX_TYPE)
        return 0;
    if (!Upper6_DwcNet_IsNonZero32(slot->ssid))
        return 0;
    if (Upper6_MemCmp(slot->ip_addr, &g_DwcZeroIpv4, 4)) {
        if (!Upper6_DwcNet_IsValidUnicast(slot->gateway))
            return 0;
        if (slot->subnet_bits > DWC_NVRAM_NETMASK_MAX_BITS)
            return 0;
        Upper6_DwcNet_PrefixLenToMask(slot->subnet_bits, &netmask);
        if (!DwcNet_HasNonZeroHostBits(slot->ip_addr, &netmask))
            return 0;
    }
    if (Upper6_MemCmp(slot->dns_primary, &g_DwcZeroIpv4, 4)) {
        if (!Upper6_DwcNet_IsValidUnicast(slot->dns_primary)
            && !Upper6_DwcNet_IsValidUnicast(slot->dns_secondary))
            return 0;
    }
    return 1;
}
