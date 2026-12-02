// FUN_0205c638 - readable. matched: src/arm9/FUN_0205c638.c
/* NitroSDK FX_InvAsync: launch 64/32 hardware divide for FX32_ONE / denom. */
#include <nitro_sdk.h>

void FX_InvAsync(fx32 denom)
{
    u32 udenom = denom;

    REG_DIVCNT = DIVCNT_MODE_64_32;
    REG_DIV_NUMER = FX_INV_NUMER;
    REG_DIV_DENOM_U64 = udenom;
}
