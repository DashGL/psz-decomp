// FUN_0201349c - readable. matched: src/arm9/FUN_0201349c.c
/* Store a VRAM base address into an NNS_G2d palette proxy slot (base + index*4 + 8). */
#include "psz_arm_tail_v1.h"

void NNS_G2dPlttProxySetBase(u32 *base, int index, u32 value)
{
    AT1_G2D_PLTT_BASE_SLOT(base, index) = value;
}
