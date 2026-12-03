// FUN_020149ec - readable. matched: src/arm9/FUN_020149ec.c
/* Forward image and palette proxy assignment to the underlying 2D renderer core instance. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetRendererImageProxy(NnsV2G2dRndCoreInstance *rnd_core, void *img_proxy, void *pltt_proxy)
{
    NNS_G2dSetRndCoreImageProxy(rnd_core, img_proxy, pltt_proxy);
}
