// FUN_020bc610 - readable. matched: src/arm9/FUN_020bc610.c
/* Compute fixed-point quotient *numer / *denom via FX_Div and store into *out_val. */
#include <psz_engine.h>

void Fx32_DivPtr(fx32 *out_val, fx32 *numer, fx32 *denom)
{
    *out_val = FX_Div(*numer, *denom);
}
