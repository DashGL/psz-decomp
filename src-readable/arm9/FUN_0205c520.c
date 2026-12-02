// FUN_0205c520 - readable. matched: src/arm9/FUN_0205c520.c
/* NitroSDK FX_Div: synchronous fixed-point division using hardware divider. */
#include <nitro_sdk.h>

fx32 FX_Div(fx32 numer, fx32 denom)
{
    FX_DivAsync(numer, denom);
    return FX_GetDivResult();
}
