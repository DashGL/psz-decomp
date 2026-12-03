// FUN_0202cbf8 - readable. matched: src/arm9/FUN_0202cbf8.c
/* Propagate a 32-bit carry into a 16-bit-limb big integer starting at start_idx. */
#include <psz_nns_arm_v2.h>

u16 *CPSi_BigIntAddCarryAt(u16 *limbs, u32 carry, s32 start_idx, s32 limb_count)
{
    while (carry && start_idx < limb_count) {
        carry += limbs[start_idx];
        limbs[start_idx] = NNS2_U16(carry);
        ++start_idx;
        carry >>= 16;
    }
    return limbs;
}
