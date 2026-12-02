// FUN_0205c574 - readable. matched: src/arm9/FUN_0205c574.c
/* NitroSDK FX_InvSqrt: fixed-point 1/sqrt(x) overlapping hardware div and sqrt. */
#include <nitro_sdk.h>

fx32 FX_InvSqrt(fx32 x)
{
    if (x > 0) {
        fx64c inv;

        FX_InvAsync(x);
        FX_SqrtAsync(x);
        inv = FX_GetDivResultFx64c();
        CP_WaitSqrt();
        return (fx32)((inv * REG_SQRT_RESULT_U32 + (1LL << 41)) >> 42);
    }
    return 0;
}
