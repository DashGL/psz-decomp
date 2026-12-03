// FUN_0202cc2c - readable. matched: src/arm9/FUN_0202cc2c.c
/* Multiply two 16-bit-limb big integers, truncating the product to limb_count limbs. */
#include <psz_nns_arm_v2.h>

void CPSi_BigIntMul(u16 *dst, u16 *lhs, u16 *rhs, s32 limb_count)
{
    s32 lhs_len;
    s32 rhs_len;
    s32 row;

    MI_CpuFill8(dst, 0, limb_count << 1);
    lhs_len = CPSi_BigIntNormLen(lhs, limb_count);
    rhs_len = CPSi_BigIntNormLen(rhs, limb_count);
    for (row = 0; row < rhs_len; row++) {
        s32 col;
        for (col = 0; col < lhs_len && col < limb_count - row; col++)
            CPSi_BigIntAddCarryAt(dst, lhs[col] * rhs[row], row + col, limb_count);
    }
}
