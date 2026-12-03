// FUN_0205fc14 - readable. matched: src/arm9/FUN_0205fc14.c
/* Finish 3D clear-image VRAM loading by waiting on DMA and restoring clear-image VRAM banks. */
#include "psz_nitro_arm_v4.h"

void GX_EndLoadClearImage(void)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE)
        MI_WaitDma(dma_ch);
    GX_SetBankForClearImage(g_GxTexLoad.clear_img_bank);
    g_GxTexLoad.clear_img_bank = 0;
    g_GxTexLoad.clear_img_size = 0;
}
