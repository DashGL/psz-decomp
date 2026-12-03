// FUN_0205f628 - readable. matched: src/arm9/FUN_0205f628.c
/* Finish main-engine OBJ extended palette loading by waiting on DMA and restoring its VRAM banks. */
#include "psz_nitro_arm_v4.h"

void GX_EndLoadOBJExtPltt(void)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE)
        MI_WaitDma(dma_ch);
    GX_SetBankForOBJExtPltt(g_GxExtPlttLoad.obj_bank);
    g_GxExtPlttLoad.obj_bank = 0;
    g_GxExtPlttLoad.obj_size = 0;
}
