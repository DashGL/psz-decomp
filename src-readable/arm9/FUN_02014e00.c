// FUN_02014e00 - readable. matched: src/arm9/FUN_02014e00.c
/* Enable or disable automatic Z-offset stepping for 2D software-sprite rendering. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dSetAutoZOffsetEnable(s32 enable)
{
    g_NnsG2dAutoZState.enabled = enable;
}
