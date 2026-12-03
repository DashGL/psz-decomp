// FUN_0206af60 - readable. matched: src/arm9/FUN_0206af60.c
/* Return the current touch-panel sampling/calibration state flag. */
#include "psz_nitro_arm_v3.h"

s32 TP_GetSamplingState(void)
{
    return g_TpSamplingState;
}
