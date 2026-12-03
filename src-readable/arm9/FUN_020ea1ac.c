// FUN_020ea1ac - readable. matched: src/arm9/FUN_020ea1ac.c
/* Return whether an IPv4 address is valid unicast with non-zero host bits. */
#include "psz_upper_v6.h"

s32 DwcNet_HasNonZeroHostBits(const void *ip_addr, const void *netmask)
{
    u32 words[2];
    if (Upper6_DwcNet_IsValidUnicast(ip_addr) == 0)
        return 0;
    MI_CpuCopy8(ip_addr, &words[1], 4);
    MI_CpuCopy8(netmask, &words[0], 4);
    if (words[1] & ~words[0])
        return 1;
    return 0;
}
