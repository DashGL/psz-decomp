// FUN_02025684 - readable. matched: src/arm9/FUN_02025684.c
/* Advance a pointer past an uncompressed or pointer-compressed DNS domain name. */
#include "psz_nns_arm_v3.h"

u8 *CPSi_DnsSkipName(u8 *name_ptr)
{
    u32 label_len = *name_ptr++;

    while (label_len) {
        if ((label_len & CPS_DNS_PTR_MASK) == CPS_DNS_PTR_MASK)
            return name_ptr + 1;
        name_ptr += label_len;
        label_len = *name_ptr++;
    }
    return name_ptr;
}
