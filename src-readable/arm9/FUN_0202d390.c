// FUN_0202d390 - readable. matched: src/arm9/FUN_0202d390.c
/* Perform one Montgomery square/multiply and reduction step on multi-precision 16-bit limbs. */
#include "psz_nns_arm_v4.h"

void CPSi_BigIntMontStep(u16 *acc_limbs, u16 *copy_buf, const u16 *mul_operand, s32 limb_count, s32 shift_limbs, const u16 *mod_limbs, const u16 *mont_inv, u16 *tmp1, u16 *tmp2)
{
    MI_CpuCopy8(acc_limbs, copy_buf, limb_count << 1);
    if (mul_operand == NNS4_BIGINT_EXP_SQUARE_SENTINEL)
        CPSi_BigIntSquare(acc_limbs, copy_buf, limb_count);
    else if (mul_operand)
        CPSi_BigIntMul4(acc_limbs, copy_buf, mul_operand, limb_count);
    CPSi_BigIntMul4(tmp1, acc_limbs, mont_inv, shift_limbs);
    MI_CpuFill8(tmp1 + shift_limbs, 0, (limb_count - shift_limbs) << 1);
    CPSi_BigIntMul4(tmp2, tmp1, mod_limbs, limb_count);
    CPSi_BigIntAdd4(acc_limbs, acc_limbs, tmp2, limb_count);
    MSL_MemMove4(acc_limbs, acc_limbs + shift_limbs, (limb_count - shift_limbs) << 1);
    MI_CpuFill8(acc_limbs + limb_count - shift_limbs, 0, shift_limbs << 1);
    switch (CPSi_BigIntCompare4(acc_limbs, mod_limbs, limb_count)) {
    case 0:
        MI_CpuFill8(acc_limbs, 0, limb_count << 1);
        return;
    case 1:
        CPSi_BigIntSub4(acc_limbs, acc_limbs, mod_limbs, limb_count);
        return;
    }
}
