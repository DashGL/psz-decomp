// FUN_0205c5dc - readable. matched: src/arm9/FUN_0205c5dc.c
/* NitroSDK FX_GetDivResultFx64c: wait for divider and read raw 64-bit fx64c result. */
#include <nitro_sdk.h>

fx64c FX_GetDivResultFx64c(void)
{
    CP_WaitDiv();
    return REG_DIV_RESULT_NV;
}
