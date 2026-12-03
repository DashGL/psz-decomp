// FUN_02014e10 - readable. matched: src/arm9/FUN_02014e10.c
/* Reset the accumulated automatic Z-offset counter back to zero. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dResetAutoZOffset(void)
{
    g_NnsG2dAutoZState.current_z = 0;
}
