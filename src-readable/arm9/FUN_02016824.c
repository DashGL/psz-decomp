// FUN_02016824 - readable. matched: src/arm9/FUN_02016824.c
/* Bind an image proxy and a palette proxy to a 2D renderer core instance. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetRndCoreImageProxy(NnsV2G2dRndCoreInstance *rnd_core, void *img_proxy, void *pltt_proxy)
{
    rnd_core->img_proxy = img_proxy;
    rnd_core->pltt_proxy = pltt_proxy;
}
