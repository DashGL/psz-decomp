// FUN_02013414 - readable. matched: src/arm9/FUN_02013414.c
/* Return the OAM work data buffer for the specified OAM manager slot. */
#include <psz_sdk_arm_v2.h>

void *NNSi_G2dGetOamManagerAffineBuffer(s32 slot_idx)
{
    return g_NnsG2dOamWork[slot_idx].oam_data;
}
