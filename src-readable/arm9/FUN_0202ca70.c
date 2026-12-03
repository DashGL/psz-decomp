// FUN_0202ca70 - readable. matched: src/arm9/FUN_0202ca70.c
/* Compute the two's-complement negation of a 16-bit-limb big integer in place. */
#include <psz_nns_arm_v2.h>

void CPSi_BigIntNegate(u16 *limbs, s32 limb_count)
{
    s32 idx;

    for (idx = 0; idx < limb_count; idx++)
        limbs[idx] = NNS2_U16(~limbs[idx]);
    CPSi_BigIntAddCarry(limbs, limbs, 1, limb_count);
}
