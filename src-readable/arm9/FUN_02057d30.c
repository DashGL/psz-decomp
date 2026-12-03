// FUN_02057d30 - readable. matched: src/arm9/FUN_02057d30.c
/* Initialize a SHA-1 digest context with FIPS 180-1 initial state vectors and zero lengths. */
#include "psz_nitro_arm_v3.h"

void MATH_SHA1Init(MATHSHA1Context *ctx)
{
    MATHSHA1State *state = MATH_SHA1_STATE(ctx);
    state->h[0] = MATH_HASH_IV_A;
    state->h[1] = MATH_HASH_IV_B;
    state->h[2] = MATH_HASH_IV_C;
    state->h[3] = MATH_HASH_IV_D;
    state->h[4] = MATH_SHA1_IV_E;
    state->len_hi = 0;
    state->len_lo = 0;
    state->block_pos = 0;
}
