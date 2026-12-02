// FUN_0205c6ac - readable. matched: src/arm9/FUN_0205c6ac.c
/* NitroSDK FX_GetSqrtResult: wait for sqrt unit and round result to fx32. */
#include <nitro_sdk.h>

fx32 FX_GetSqrtResult(void)
{
    CP_WaitSqrt();
    return (REG_SQRT_RESULT_U32 + 512) >> 10;
}
