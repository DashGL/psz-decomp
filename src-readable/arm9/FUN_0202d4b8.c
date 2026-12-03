// FUN_0202d4b8 - readable. matched: src/arm9/FUN_0202d4b8.c
/* Compute Montgomery modular exponentiation base^exp mod modulus over 16-bit limbs. */
#include "psz_nns_arm_v4.h"

void CPSi_BigIntMontModExp(u16 *out_limbs, const u16 *base_limbs, const u16 *exp_limbs, s32 limb_count, const u16 *mod_limbs)
{
    s32 mod_len;
    u32 bit_idx;
    u16 *radix_buf, *mont_base, *copy_buf, *div_work, *mont_inv, *tmp1, *tmp2;

    radix_buf = g_CpsAllocFnUnk(NNS4_U32(limb_count) * CPS_BIGINT_MONT_WORK_MULT);
    if (!radix_buf)
        return;
    MI_CpuFill8(radix_buf, 0, NNS4_U32(limb_count) * CPS_BIGINT_MONT_WORK_MULT);
    mont_inv = radix_buf + limb_count;
    mont_base = mont_inv + limb_count;
    tmp1 = mont_base + limb_count;
    tmp2 = tmp1 + limb_count;
    copy_buf = tmp2 + limb_count;
    div_work = copy_buf + limb_count;
    mod_len = CPSi_BigIntNormLen4(mod_limbs, limb_count);
    radix_buf[mod_len] = 1;
    CPSi_BigIntModInverse(mont_inv, radix_buf, mod_limbs, limb_count, mont_base);
    CPSi_BigIntMul4(tmp1, radix_buf, mont_inv, limb_count);
    CPSi_BigIntSubBorrow4(mont_inv, tmp1, 1, limb_count);
    CPSi_BigIntDivMod(mont_inv, mont_inv, mod_limbs, 0, limb_count, div_work);
    CPSi_BigIntMul4(mont_base, base_limbs, radix_buf, limb_count);
    CPSi_BigIntDivMod(0, mont_base, mod_limbs, mont_base, limb_count, div_work);
    CPSi_BigIntDivMod(0, radix_buf, mod_limbs, out_limbs, limb_count, div_work);
    for (bit_idx = 0; bit_idx < (NNS4_U32(mod_len) << 4); bit_idx++) {
        CPSi_BigIntMontStep(out_limbs, copy_buf, NNS4_BIGINT_EXP_SQUARE_SENTINEL, limb_count, mod_len, mod_limbs, mont_inv, tmp1, tmp2);
        if (NNS4_BIGINT_BIT_TEST(exp_limbs, mod_len, bit_idx))
            CPSi_BigIntMontStep(out_limbs, copy_buf, mont_base, limb_count, mod_len, mod_limbs, mont_inv, tmp1, tmp2);
    }
    CPSi_BigIntMontStep(out_limbs, copy_buf, 0, limb_count, mod_len, mod_limbs, mont_inv, tmp1, tmp2);
    g_CpsFreeFn4Unk(radix_buf);
}
