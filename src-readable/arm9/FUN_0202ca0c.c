// FUN_0202ca0c - readable. matched: src/arm9/FUN_0202ca0c.c
/* Add a scalar carry into a 16-bit-limb big integer and copy any remaining upper limbs. */
#include <psz_nns_arm_v2.h>

void CPSi_BigIntAddCarry(u16 *dst, const u16 *src, u32 carry, s32 limb_count)
{
    s32 idx = 0;

    while (idx < limb_count) {
        carry += src[idx];
        dst[idx] = NNS2_U16(carry);
        carry >>= 16;
        if (!carry)
            break;
        idx++;
    }
    if (dst == src)
        return;
    idx++;
    while (idx < limb_count) {
        dst[idx] = src[idx];
        idx++;
    }
}
