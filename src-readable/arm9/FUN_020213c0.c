// FUN_020213c0 - readable. matched: src/arm9/FUN_020213c0.c
/* Compute the 16-bit ones'-complement internet checksum over an aligned or unaligned buffer. */
#include "psz_nns_arm_v3.h"

u32 CPSi_CalcChecksum(u32 buf_addr, u32 byte_len, u32 init_sum)
{
    u32 folded;

    if (buf_addr & 1) {
        while (byte_len > 1) {
            init_sum += NNS3_READ_BE16(buf_addr);
            buf_addr += 2;
            byte_len -= 2;
        }
    } else {
        s32 seed = NNS3_U16(init_sum);
        init_sum = NNS3_SWAP16(seed);
        while (byte_len > 1) {
            init_sum += NNS3_READ_U16(buf_addr);
            buf_addr += 2;
            byte_len -= 2;
        }
        folded = NNS3_SWAP32_HALVES(init_sum);
        init_sum = NNS3_ROT16_32(folded);
    }
    if (byte_len)
        init_sum += NNS3_READ_U8(buf_addr) << 8;
    folded = (init_sum & CPS_CHECKSUM_ONES_COMP_MASK) + (init_sum >> 16);
    folded += folded >> 16;
    return folded & CPS_CHECKSUM_ONES_COMP_MASK;
}
