// FUN_0205fc98 - readable. matched: src/arm9/FUN_0205fc98.c
/* Count the number of set bits in a 32-bit word using parallel bit-field summation. */
#include <psz_nns_g3d.h>

u32 MATH_CountPopulation(u32 bits)
{
    u32 pair_sum;

    bits -= (bits >> 1) & MATH_POPCNT_MASK1;
    pair_sum = (bits & MATH_POPCNT_MASK2) + ((bits >> 2) & MATH_POPCNT_MASK2);
    bits = (pair_sum + (pair_sum >> 4)) & MATH_POPCNT_MASK4;
    bits += bits >> 8;
    bits += bits >> 16;
    return bits & 255;
}
