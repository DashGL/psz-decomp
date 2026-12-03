// FUN_0202c970 - readable. matched: src/arm9/FUN_0202c970.c
/* Add two multi-precision 16-bit limb arrays into dst and zero-pad remaining high limbs. */
#include "psz_nns_arm_v3.h"

void CPSi_BigIntAdd(u16 *dst, const u16 *lhs, const u16 *rhs, s32 limb_count)
{
    s32 len_lhs = CPSi_BigIntNormLen(lhs, limb_count);
    s32 len_rhs = CPSi_BigIntNormLen(rhs, limb_count);
    s32 idx;
    u32 carry;

    if (len_lhs < len_rhs)
        len_lhs = len_rhs;
    if (len_lhs != limb_count)
        len_lhs++;
    carry = 0;
    for (idx = 0; idx < len_lhs; idx++) {
        u32 sum = lhs[idx] + rhs[idx] + carry;
        dst[idx] = NNS3_U16(sum);
        carry = sum >> 16;
    }
    if (dst != lhs && dst != rhs)
        MI_CpuFill8(dst + idx, 0, NNS3_U32((limb_count - idx) << 1));
}
