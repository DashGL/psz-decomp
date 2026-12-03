// FUN_020167e4 - readable. matched: src/arm9/FUN_020167e4.c
/* Clear and initialize a NitroSystem 2D renderer core instance to its default settings. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dInitRndCore(NnsV2G2dRndCoreInstance *rnd_core)
{
    NNS_V2_MI_FILL16(0, rnd_core, NNS_G2D_RNDCORE_SIZE);
    rnd_core->surface = 0;
    rnd_core->surface_type = 2;
    rnd_core->img_proxy = 0;
    rnd_core->pltt_proxy = 0;
    rnd_core->flip_flag = 0;
    rnd_core->base_2d_flag = 1;
    rnd_core->affine_params = 0;
}
