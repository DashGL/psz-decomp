// FUN_0202ccd8 - readable. matched: src/arm9/FUN_0202ccd8.c
/* Multiply a 16-bit-limb big integer by a scalar factor and zero-fill unused upper limbs. */
#include <psz_nns_arm_v2.h>

void CPSi_BigIntMulU16(u16 *dst, const u16 *src, u32 factor, s32 limb_count)
{
    s32 active_len = CPSi_BigIntNormLen(src, limb_count);
    u32 carry = 0;
    s32 idx = 0;

    for (; idx < active_len; idx++) {
        u32 prod = factor * src[idx] + carry;
        dst[idx] = NNS2_U16(prod);
        carry = prod >> 16;
    }
    if (idx < limb_count)
        dst[idx++] = NNS2_U16(carry);
    MI_CpuFill8(&dst[idx], 0, (limb_count - idx) << 1);
}
