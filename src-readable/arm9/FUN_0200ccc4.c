// FUN_0200ccc4 - readable. matched: src/arm9/FUN_0200ccc4.c
/* Initialize NNS 2D, power on all 2D/3D engines, initialize GX/G3X state, and configure display registers. */
#include "psz_arm9_final_a.h"

void FaDisplay_InitHardware(void)
{
    FaNns_G2dInit();
    FA_REG_POWCNT1 = (FA_REG_POWCNT1 & ~FA_POWCNT1_ALL_2D_3D_MASK) | FA_POWCNT1_ALL_2D_3D_MASK;
    FaGx_SetDispSelect();
    FaG3x_Init();
    FaG3x_InitMtxStack();
    FaDisplay_Configure2D3D();
    FaGfx_InitDefaultPalette();
}
