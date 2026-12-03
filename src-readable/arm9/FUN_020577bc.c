// FUN_020577bc - readable. matched: src/arm9/FUN_020577bc.c
/* Initialize an MD5 digest context with RFC 1321 initial state vectors and zero byte count. */
#include "psz_nitro_arm_v3.h"

MATHMD5Context *MATH_MD5Init(MATHMD5Context *ctx)
{
    ctx->state[0] = MATH_HASH_IV_A;
    ctx->state[1] = MATH_HASH_IV_B;
    ctx->state[2] = MATH_HASH_IV_C;
    ctx->state[3] = MATH_HASH_IV_D;
    ctx->count_lo = 0;
    ctx->count_hi = 0;
    return ctx;
}
