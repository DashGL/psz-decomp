// FUN_0205f52c - readable. matched: src/arm9/FUN_0205f52c.c
/* Finish main-engine BG extended palette loading by waiting on DMA and restoring its VRAM banks. */
#include "psz_nitro_arm_v4.h"

void GX_EndLoadBGExtPltt(void)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE)
        MI_WaitDma(dma_ch);
    GX_SetBankForBGExtPltt(g_GxExtPlttLoad.bg_bank);
    g_GxExtPlttLoad.bg_bank = 0;
    g_GxExtPlttLoad.bg_offset = 0;
    g_GxExtPlttLoad.bg_size = 0;
}
