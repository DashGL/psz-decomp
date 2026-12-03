// FUN_0205f980 - readable. matched: src/arm9/FUN_0205f980.c
/* Finish 3D texture VRAM loading by waiting on DMA, restoring texture banks, and clearing state. */
#include "psz_nitro_arm_v4.h"

void GX_EndLoadTex(void)
{
    u32 dma_ch = g_GxDefaultDmaNoArr[0];
    if (dma_ch != GX_DMA_NOT_USE)
        MI_WaitDma(dma_ch);
    GX_SetBankForTex(g_GxTexLoadMain.tex_bank);
    g_GxTexLoadMain.tex_dst_offset = 0;
    g_GxTexLoadMain.tex_offset = 0;
    g_GxTexLoadMain.tex_size = 0;
    g_GxTexLoadMain.tex_bank = 0;
}
