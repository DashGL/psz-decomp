// FUN_0202cb58 - readable. matched: src/arm9/FUN_0202cb58.c
/* Subtract a scalar borrow from a 16-bit-limb big integer and copy any remaining upper limbs. */
#include <psz_nns_arm_v2.h>

u16 *CPSi_BigIntSubBorrow(u16 *dst, const u16 *src, u32 borrow, s32 limb_count)
{
    s32 idx = 0;

    if (limb_count > 0) {
        do {
            u32 diff = NNS2_U32(src[idx]) - borrow;
            borrow = (diff >> 16) & 1u;
            dst[idx] = NNS2_U16(diff);
            if (!borrow)
                break;
            ++idx;
        } while (idx < limb_count);
    }
    if (dst == src)
        return dst;
    ++idx;
    for (; idx < limb_count; ++idx)
        dst[idx] = src[idx];
    return dst;
}
