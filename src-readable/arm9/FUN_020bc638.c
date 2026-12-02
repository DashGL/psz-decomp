// FUN_020bc638 - readable. matched: src/arm9/FUN_020bc638.c
/* Compute fixed-point inverse square root of *in_val via FX_InvSqrt and store into *out_val. */
#include <psz_engine.h>

void Fx32_InvSqrtPtr(fx32 *out_val, const fx32 *in_val)
{
    *out_val = FX_InvSqrt(*in_val);
}
