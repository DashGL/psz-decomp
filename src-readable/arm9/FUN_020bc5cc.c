// FUN_020bc5cc - readable. matched: src/arm9/FUN_020bc5cc.c
/* Multiply a fixed-point scalar by factor without mutating the source operand. */
#include <psz_engine_v4.h>

void Fx32_MulToDst(fx32 *dst, const fx32 *src, const fx32 *factor)
{
    fx32 scratch = *src;

    *dst = *Fx32_MulInPlace(&scratch, factor);
}
