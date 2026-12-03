// FUN_020eb880 - readable. matched: src/arm9/FUN_020eb880.c
/* Static initializer: compute symmetric fixed-point division bounds into the bounds table. */
#include "psz_upper_v4.h"

fx32 StaticInit_FxDivBoundsTable(void)
{
    fx32 bound = FX_Div(STATIC_FX_DIV_NUMER_A, STATIC_FX_DIV_DENOM);
    g_StaticFxDivBounds[0] = bound;
    g_StaticFxDivBounds[1] = -bound;
    bound = FX_Div(STATIC_FX_DIV_NUMER_B, STATIC_FX_DIV_DENOM);
    g_StaticFxDivBounds[3] = bound;
    bound = -bound;
    g_StaticFxDivBounds[2] = bound;
    return bound;
}
