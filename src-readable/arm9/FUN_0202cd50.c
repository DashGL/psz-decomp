// FUN_0202cd50 - readable. matched: src/arm9/FUN_0202cd50.c
/* Square a multi-precision 16-bit-limb integer using diagonal products and doubled cross-terms. */
#include "psz_nns_arm_v4.h"

void CPSi_BigIntSquare(u16 *dst_limbs, const u16 *src_limbs, s32 limb_count)
{
    s32 norm_len = CPSi_BigIntNormLen4(src_limbs, limb_count);
    s32 row, col;
    u32 prod;
    s32 out_pos;

    if (limb_count > (norm_len << 1))
        MI_CpuFill8(dst_limbs + (norm_len << 1), 0, (limb_count - (norm_len << 1)) << 1);
    for (row = 0; row < norm_len; row++) {
        out_pos = row << 1;
        if (out_pos >= limb_count)
            break;
        prod = NNS4_U32(src_limbs[row]) * NNS4_U32(src_limbs[row]);
        dst_limbs[out_pos] = NNS4_U16(prod);
        if (out_pos == limb_count - 1)
            break;
        dst_limbs[out_pos + 1] = NNS4_U16(prod >> 16);
    }
    for (row = 0; row < norm_len; row++) {
        for (col = row + 1; col < norm_len && (out_pos = row + col) < limb_count; col++) {
            prod = NNS4_U32(src_limbs[col]) * NNS4_U32(src_limbs[row]);
            if (prod <= CPS_BIGINT_HALF_MAX_PROD)
                CPSi_BigIntAddCarryAt4(dst_limbs, prod << 1, out_pos, limb_count);
            else {
                CPSi_BigIntAddCarryAt4(dst_limbs, prod, out_pos, limb_count);
                CPSi_BigIntAddCarryAt4(dst_limbs, prod, out_pos, limb_count);
            }
        }
    }
}
