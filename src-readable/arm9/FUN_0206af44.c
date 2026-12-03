// FUN_0206af44 - readable. matched: src/arm9/FUN_0206af44.c
/* Read the latest auto-sampled touch panel point and apply calibration in place. */
#include "psz_nitro_arm_v4.h"

void TP_GetLatestCalibratedPointInAuto(TPData *result)
{
    TP_GetLatestRawPointInAuto(result);
    TP_GetCalibratedPoint(result, result);
}
