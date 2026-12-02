// FUN_0205c600 - readable. matched: src/arm9/FUN_0205c600.c
/* NitroSDK FX_GetDivResult: wait for divider and round fx64c quotient to fx32. */
#include <nitro_sdk.h>

fx32 FX_GetDivResult(void)
{
    CP_WaitDiv();
    return (fx32)((REG_DIV_RESULT_U64 + FX_DIV_ROUND_BIAS) >> 20);
}
