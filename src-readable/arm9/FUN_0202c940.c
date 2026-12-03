// FUN_0202c940 - readable. matched: src/arm9/FUN_0202c940.c
/* Return the sign of a two's-complement 16-bit-limb big integer (-1, 0, or 1). */
#include <psz_nns_arm_v2.h>

s32 CPSi_BigIntSign(const u16 *limbs, u32 limb_count)
{
    if (limbs[limb_count - 1] & CPS_BIGINT_SIGN_BIT)
        return -1;
    return CPSi_BigIntNormLen(limbs, limb_count) != 0;
}
