// FUN_0202c918 - readable. matched: src/arm9/FUN_0202c918.c
/* Return the effective length of a 16-bit-limb big integer after stripping leading zero limbs. */
#include <psz_nns_arm_v2.h>

u32 CPSi_BigIntNormLen(const u16 *limbs, u32 limb_count)
{
    while (limb_count && !limbs[limb_count - 1])
        --limb_count;
    return limb_count;
}
