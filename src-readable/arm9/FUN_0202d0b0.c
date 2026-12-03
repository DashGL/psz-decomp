// FUN_0202d0b0 - readable. matched: src/arm9/FUN_0202d0b0.c
/* Compute multi-precision modular exponentiation by binary square-and-multiply on 16-bit limbs. */
#include "psz_nns_arm_v4.h"

void CPSi_BigIntModExp(u16 *out_limbs, const void *base_limbs, const u16 *exp_limbs, u32 limb_count, const void *mod_limbs)
{
    u16 *prod_buf = g_CpsAllocFn(limb_count << 3);
    u16 *div_work;
    u32 bit_idx;

    if (!prod_buf)
        return;
    div_work = prod_buf + limb_count;
    MI_CpuFill8(out_limbs + 1, 0, (limb_count - 1) << 1);
    out_limbs[0] = 1;
    for (bit_idx = (limb_count - CPSi_BigIntNormLen4(exp_limbs, limb_count)) << 4; bit_idx < (limb_count << 4); bit_idx++) {
        if (NNS4_BIGINT_BIT_TEST(exp_limbs, limb_count, bit_idx)) {
            MI_CpuCopy8(base_limbs, out_limbs, limb_count << 1);
            bit_idx++;
            break;
        }
    }
    if (bit_idx < (limb_count << 4)) {
        u32 byte_len = limb_count << 1;

        do {
            CPSi_BigIntSquare(prod_buf, out_limbs, limb_count);
            MI_CpuCopy8(prod_buf, out_limbs, byte_len);
            if (mod_limbs)
                CPSi_BigIntDivMod(0, out_limbs, mod_limbs, out_limbs, limb_count, div_work);
            if (NNS4_BIGINT_BIT_TEST(exp_limbs, limb_count, bit_idx)) {
                CPSi_BigIntMul4(prod_buf, out_limbs, base_limbs, limb_count);
                MI_CpuCopy8(prod_buf, out_limbs, byte_len);
                if (mod_limbs)
                    CPSi_BigIntDivMod(0, out_limbs, mod_limbs, out_limbs, limb_count, div_work);
            }
            bit_idx++;
        } while (bit_idx < (limb_count << 4));
    }
    g_CpsFreeFn4(prod_buf);
}
