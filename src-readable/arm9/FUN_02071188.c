// FUN_02071188 - readable. matched: src/arm9/FUN_02071188.c
/* Advance the 64-bit field LCG state and return a 12-bit scaled pseudo-random value. */
#include <psz_gameplay_v3.h>

u32 FieldRng_Next12Bit(void)
{
    u64 *state = g_FieldRngState;
    u64 next_val = state[2] + Gp3_MulU64(state[1], state[0]);
    state[0] = next_val;
    return Gp3_MulU64(next_val >> 32, FIELD_RNG_MODULO_MASK) >> 32;
}
