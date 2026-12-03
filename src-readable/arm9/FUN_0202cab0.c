// FUN_0202cab0 - readable. matched: src/arm9/FUN_0202cab0.c
/* Subtract rhs from lhs across multi-precision 16-bit limb arrays and zero remaining high limbs. */
#include "psz_nns_arm_v3.h"

void CPSi_BigIntSub(u16 *dst, const u16 *lhs, const u16 *rhs, s32 limb_count)
{
    s32 len_lhs = CPSi_BigIntNormLen(lhs, limb_count);
    s32 len_rhs = CPSi_BigIntNormLen(rhs, limb_count);
    s32 idx;
    s32 borrow;

    if (len_lhs < len_rhs)
        len_lhs = len_rhs;
    if (len_lhs != limb_count)
        len_lhs++;
    borrow = 0;
    idx = 0;
    while (idx < len_lhs || (idx < limb_count && borrow)) {
        s32 diff = borrow + (lhs[idx] - rhs[idx]);
        dst[idx] = NNS3_U16(diff);
        borrow = diff >> 16;
        idx++;
    }
    if (dst != lhs && dst != rhs)
        MI_CpuFill8(dst + idx, 0, NNS3_U32((limb_count - idx) << 1));
}
