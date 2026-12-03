// FUN_020c786c - readable. matched: src/arm9/FUN_020c786c.c
/* Advance a Park-Miller minimal standard PRNG state (x * 16807 mod 2^31 - 1). */
#include "psz_upper_v2.h"

u32 GsRng_Step(u32 state)
{
    u32 low_part = GS_RNG_MULT * (state & GS_RNG_LO_MASK);
    u32 high_part = GS_RNG_MULT * (state >> 16);
    low_part += (high_part & GS_RNG_HI_MASK) << 16;
    if (low_part > GS_RNG_MOD_MASK) {
        low_part &= GS_RNG_MOD_MASK;
        ++low_part;
    }
    low_part += high_part >> 15;
    if (low_part > GS_RNG_MOD_MASK) {
        low_part &= GS_RNG_MOD_MASK;
        ++low_part;
    }
    return low_part;
}
