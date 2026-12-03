// FUN_020dc60c - readable. matched: src/arm9/FUN_020dc60c.c
/* Convert a CIDR prefix length (0..32) into a big-endian IPv4 subnet mask. */
#include "psz_upper_v5.h"

u32 DwcBm_PrefixToNetmaskBE(u32 prefix_bits)
{
    s32 shift_idx;
    s32 zero_bits = DWC_BM_NETMASK_BITS - prefix_bits;
    u32 mask = DWC_BM_ALL_ONES;
    for (shift_idx = 0; shift_idx < zero_bits; shift_idx++)
        mask <<= 1;
    return UPPER5_BSWAP32(mask);
}
