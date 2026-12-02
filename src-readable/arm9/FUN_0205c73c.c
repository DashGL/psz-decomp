// FUN_0205c73c - readable. matched: src/arm9/FUN_0205c73c.c
/* NitroSDK FX_ModS32: 32-bit signed integer remainder via hardware divider. */
#include <nitro_sdk.h>

s32 FX_ModS32(s32 numer, s32 denom)
{
    CPDivRegs *div_regs = CP_DIV_REGS;
    u32 udenom = denom;

    div_regs->cnt = DIVCNT_MODE_32_32;
    div_regs->numer_l = numer;
    div_regs->denom = udenom;
    CP_WaitDivRegs(div_regs);
    return REG_DIVREM_RESULT_32;
}
