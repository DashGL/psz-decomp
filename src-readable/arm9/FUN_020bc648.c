// FUN_020bc648 - readable. matched: src/arm9/FUN_020bc648.c
/* Compute fixed-point reciprocal of *in_val via FX_Inv and store into *out_val. */
#include <psz_engine.h>

void Fx32_InvPtr(fx32 *out_val, const fx32 *in_val)
{
    *out_val = FX_Inv(*in_val);
}
