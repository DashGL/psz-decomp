// FUN_020bc628 - readable. matched: src/arm9/FUN_020bc628.c
/* Compute fixed-point square root of *in_val via FX_Sqrt and store into *out_val. */
#include <psz_engine.h>

void Fx32_SqrtPtr(fx32 *out_val, const fx32 *in_val)
{
    *out_val = FX_Sqrt(*in_val);
}
