// FUN_020168cc - readable. matched: src/arm9/FUN_020168cc.c
/* Return whether horizontal sprite flipping is enabled on a 2D renderer core instance. */
#include <psz_sdk_arm_v2.h>

s32 NNS_G2dIsRndCoreFlipH(const NnsV2G2dRndCoreInstance *rnd_core)
{
    return NNS_V2_IS_BIT_SET(rnd_core->flip_flag, NNS_G2D_RNDCORE_FLIP_H);
}
