// FUN_020ea140 - readable. matched: src/arm9/FUN_020ea140.c
/* Count the number of set bits across a 4-byte IPv4 subnet mask. */
#include "psz_upper_v4.h"

u8 DwcNet_CountMaskBits(const u8 *ipv4_mask)
{
    s32 bit_count;
    s32 byte_idx, bit_idx;
    for (byte_idx = 0, bit_count = 0; byte_idx < DWC_NET_IPV4_OCTETS; byte_idx++)
        for (bit_idx = 0; bit_idx < DWC_NET_BITS_PER_BYTE; bit_idx++)
            if ((ipv4_mask[byte_idx] >> bit_idx) & 1)
                bit_count++;
    return bit_count;
}
