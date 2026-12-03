// FUN_020168c4 - readable. matched: src/arm9/FUN_020168c4.c
/* Bind the active target surface to a 2D renderer core instance. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetRndCoreSurface(NnsV2G2dRndCoreInstance *rnd_core, NnsV2G2dRndCoreSurface *target_surface)
{
    rnd_core->surface = target_surface;
}
