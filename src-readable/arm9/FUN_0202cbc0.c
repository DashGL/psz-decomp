// FUN_0202cbc0 - readable. matched: src/arm9/FUN_0202cbc0.c
/* Compare two unsigned 16-bit-limb big integers from most-significant limb down. */
#include <psz_nns_arm_v2.h>

s32 CPSi_BigIntCompare(const u16 *lhs, const u16 *rhs, u32 limb_count)
{
    s32 idx;

    for (idx = NNS2_S32(limb_count) - 1; idx >= 0; idx--) {
        if (lhs[idx] > rhs[idx])
            return 1;
        if (lhs[idx] < rhs[idx])
            return -1;
    }
    return 0;
}
