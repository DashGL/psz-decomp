// FUN_0205fa6c - readable. matched: src/arm9/FUN_0205fa6c.c
/* Finish 3D texture palette loading by waiting on DMA and restoring texture palette VRAM banks. */
#include "psz_nitro_arm_v4.h"

void GX_EndLoadTexPltt(void)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE)
        MI_WaitDma(dma_ch);
    GX_SetBankForTexPltt(g_GxTexLoad.tex_pltt_bank);
    g_GxTexLoad.tex_pltt_bank = 0;
    g_GxTexLoad.tex_pltt_size = 0;
}
