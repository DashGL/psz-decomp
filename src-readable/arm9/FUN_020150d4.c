// FUN_020150d4 - readable. matched: src/arm9/FUN_020150d4.c
/* Transition the main 2D engine BG mode using a lookup table while preserving BG0 2D/3D selection. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGChangeMainGraphicsMode(u8 *mode_table)
{
    s32 next_mode = mode_table[REG_DISPCNT & NNS_G2D_BG_MODE_MASK];
    u32 bg0_3d = NNS_V2_IS_BG0_3D(REG_DISPCNT);

    if (next_mode >= NNS_G2D_BG_MODE_WRAP)
        next_mode -= NNS_G2D_BG_MODE_WRAP;
    GX_SetGraphicsMode(1, NNS_V2_U32(next_mode), bg0_3d);
}
