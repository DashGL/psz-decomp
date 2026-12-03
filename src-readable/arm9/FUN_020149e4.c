// FUN_020149e4 - readable. matched: src/arm9/FUN_020149e4.c
/* Return the target render surface list registered on a NitroSystem 2D renderer instance. */
#include <psz_sdk_arm_v2.h>

void *NNS_G2dGetRendererSurfaceList(NnsV2G2dRndInstance *rnd_inst)
{
    return rnd_inst->surface_list;
}
