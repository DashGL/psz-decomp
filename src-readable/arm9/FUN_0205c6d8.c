// FUN_0205c6d8 - readable. matched: src/arm9/FUN_0205c6d8.c
/* NitroSDK FX_DivAsync: launch 64/32 hardware divide for fixed-point numer / denom. */
#include <nitro_sdk.h>

void FX_DivAsync(fx32 numer, fx32 denom)
{
    REG_DIVCNT = DIVCNT_MODE_64_32;
    REG_DIV_NUMER_L = 0;
    REG_DIV_NUMER_H = numer;
    REG_DIV_DENOM_L = denom;
    REG_DIV_DENOM_H = 0;
}
