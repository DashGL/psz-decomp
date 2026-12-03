// FUN_020168bc - readable. matched: src/arm9/FUN_020168bc.c
/* Set the Z depth coordinate used for 3D software-sprite rendering on a renderer core instance. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetRndCore3DSoftSpriteZvalue(NnsV2G2dRndCoreInstance *rnd_core, fx32 depth_z)
{
    rnd_core->z_for_3d = depth_z;
}
