// FUN_0205e4f0 - readable. matched: src/arm9/FUN_0205e4f0.c
/* Update 2D color-blend brightness direction in BLDCNT and magnitude in BLDY. */
#include "psz_nitro_arm_v4.h"

void G2x_ChangeBlendBrightness_(G2BlendRegs *regs, s32 brightness)
{
    u32 bld_ctrl = regs->bldcnt;
    u32 effect_mode = bld_ctrl & G2_BLDCNT_EFFECT_MASK;
    if (brightness < 0) {
        if (effect_mode == G2_BLDCNT_EFFECT_BRIGHT_INC)
            regs->bldcnt = (bld_ctrl & ~G2_BLDCNT_EFFECT_MASK) | G2_BLDCNT_EFFECT_BRIGHT_DEC;
        regs->bldy = N4_NEG_U32(brightness);
    } else {
        if (effect_mode == G2_BLDCNT_EFFECT_BRIGHT_DEC)
            regs->bldcnt = (bld_ctrl & ~G2_BLDCNT_EFFECT_MASK) | G2_BLDCNT_EFFECT_BRIGHT_INC;
        regs->bldy = brightness;
    }
}
