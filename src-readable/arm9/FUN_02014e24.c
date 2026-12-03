// FUN_02014e24 - readable. matched: src/arm9/FUN_02014e24.c
/* Set the per-sprite automatic Z-offset increment value. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dSetAutoZOffsetStep(s32 z_step)
{
    g_NnsG2dAutoZStep[0] = z_step;
}
