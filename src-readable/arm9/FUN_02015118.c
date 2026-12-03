// FUN_02015118 - readable. matched: src/arm9/FUN_02015118.c
/* Transition the sub 2D engine BG mode using an 8-entry mode transition table. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGChangeSubGraphicsMode(u8 *mode_table)
{
    s32 next_mode = mode_table[REG_DB_DISPCNT & NNS_G2D_BG_MODE_MASK];

    if (next_mode >= NNS_G2D_BG_MODE_WRAP)
        next_mode -= NNS_G2D_BG_MODE_WRAP;
    GXS_SetGraphicsMode(NNS_V2_U32(next_mode));
}
