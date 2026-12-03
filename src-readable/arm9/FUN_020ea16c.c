// FUN_020ea16c - readable. matched: src/arm9/FUN_020ea16c.c
/* Convert a CIDR prefix length into a big-endian 4-byte IPv4 subnet mask. */
#include "psz_upper_v4.h"

void DwcNet_PrefixLenToMask(s32 prefix_len, u8 *out_mask)
{
    s32 byte_idx;
    u32 mask = DWC_NET_MASK_ALL_ONES ^ (DWC_NET_MASK_ALL_ONES >> prefix_len);
    for (byte_idx = 0; byte_idx < DWC_NET_IPV4_OCTETS; byte_idx++)
        out_mask[byte_idx] = mask >> (24 - byte_idx * 8);
}
