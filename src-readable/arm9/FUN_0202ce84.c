// FUN_0202ce84 - readable. matched: src/arm9/FUN_0202ce84.c
/* Shift a single 16-bit big-integer limb into the upper 32 bits of a 64-bit unsigned value. */
#include <psz_nns_arm_v2.h>

u64 CPSi_BigIntLimbToHighU64(const u16 *limb_ptr)
{
    return NNS2_SHIFT_LIMB_HIGH64(*limb_ptr);
}
