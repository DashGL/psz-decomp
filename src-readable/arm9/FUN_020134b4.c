// FUN_020134b4 - readable. matched: src/arm9/FUN_020134b4.c
/* Check whether an NNS_G2d palette proxy slot holds a valid VRAM base address (entry != -1). */
#include "psz_arm_tail_v1.h"

int NNS_G2dPlttProxyIsLoaded(u32 *base, int index)
{
    return AT1_G2D_PLTT_LOADED_SLOT(base, index) != -1;
}
