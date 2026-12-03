// FUN_02013464 - readable. matched: src/arm9/FUN_02013464.c
/* Check whether an NNS_G2d image proxy slot holds a valid VRAM base address (entry != 0xffffffff). */
#include "psz_arm_tail_v1.h"

int NNS_G2dImgProxyIsLoaded(u32 *table, int index)
{
    u32 occupied = AT1_U32(-1);

    occupied = table[index] != occupied;
    return occupied;
}
