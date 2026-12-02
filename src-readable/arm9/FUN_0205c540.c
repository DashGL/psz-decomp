// FUN_0205c540 - readable. matched: src/arm9/FUN_0205c540.c
/* NitroSDK FX_Sqrt: fixed-point square root via the 64-bit hardware sqrt unit. */
#include <nitro_sdk.h>

fx32 FX_Sqrt(fx32 x)
{
    CPSqrtRegs *sqrt_regs = CP_SQRT_REGS;

    if (x <= 0)
        return 0;
    sqrt_regs->cnt = SQRTCNT_MODE_64;
    sqrt_regs->param_l = 0;
    sqrt_regs->param_h = x;
    return FX_GetSqrtResult();
}
