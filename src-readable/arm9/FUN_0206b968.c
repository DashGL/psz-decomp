// FUN_0206b968 - readable. matched: src/arm9/FUN_0206b968.c
/* Spin-send a single 32-bit command word to ARM7 over the PM PXI FIFO tag. */
#include "psz_nitro_arm_v4.h"

void PMi_SendPxiData(u32 pxi_word)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, pxi_word, 0)) {}
}
