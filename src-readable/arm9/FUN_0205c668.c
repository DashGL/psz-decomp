// FUN_0205c668 - readable. matched: src/arm9/FUN_0205c668.c
/* NitroSDK FX_SqrtAsync: launch 64-bit hardware square root for fixed-point x. */
#include <nitro_sdk.h>

void FX_SqrtAsync(fx32 x)
{
    CPSqrtRegs *sqrt_regs = CP_SQRT_REGS;

    if (x > 0) {
        sqrt_regs->cnt = SQRTCNT_MODE_64;
        sqrt_regs->param_l = 0;
        sqrt_regs->param_h = x;
    } else {
        sqrt_regs->cnt = SQRTCNT_MODE_64;
        sqrt_regs->param_l = 0;
        sqrt_regs->param_h = 0;
    }
}
