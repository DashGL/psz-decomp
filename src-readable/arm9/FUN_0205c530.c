// FUN_0205c530 - readable. matched: src/arm9/FUN_0205c530.c
/* NitroSDK FX_Inv: synchronous fixed-point reciprocal using hardware divider. */
#include <nitro_sdk.h>

fx32 FX_Inv(fx32 denom)
{
    FX_InvAsync(denom);
    return FX_GetDivResult();
}
