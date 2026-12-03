// FUN_02016830 - readable. matched: src/arm9/FUN_02016830.c
/* Register OAM attribute and affine parameter submission callbacks on a renderer core instance. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetRndCoreOamRegisterFunc(NnsV2G2dRndCoreInstance *rnd_core, void *oam_reg_fn, void *affine_reg_fn)
{
    rnd_core->oam_reg_func = oam_reg_fn;
    rnd_core->oam_affine_reg_func = affine_reg_fn;
}
