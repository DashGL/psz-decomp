// FUN_02014308 - readable. matched: src/arm9/FUN_02014308.c
/* Prepend a target surface node onto a 2D renderer instance's surface linked list. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dAddRendererTargetSurface(NnsV4G2dRndTargetOwner *rnd, NnsV4G2dRndSurfaceLink *surface)
{
    surface->next = rnd->surface_head;
    rnd->surface_head = surface;
}
