// FUN_02014e34 - readable. matched: src/arm9/FUN_02014e34.c
/* Return the current per-sprite automatic Z-offset increment value. */
#include <psz_sdk_arm_v2.h>

s32 NNSi_G2dGetAutoZOffsetStep(void)
{
    return g_NnsG2dAutoZStep[0];
}
